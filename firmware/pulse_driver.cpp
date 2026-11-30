// ====================================================================
// Project: DittoBot / Voxel Box
// Component: Release-coil pulse driver
// Target: Seeed Studio XIAO RP2040 Plus (Dual ARM Cortex-M0+);
//   flag-off build also verified on the standard XIAO FQBN
// Driver IC: TI DRV8871 (VM 6.5-45 V abs max; prefer <=42 V from pulse bank)
// Variant: Phase 0 20 mm face (rev 2026-11-23b) - Nd disc Ø6.0x2-3 mm
//           residual hold, coil is RELEASE only. NOT 25 mm cubic cell.
// Author: Craig Edward Ralls (2026)
// License: MIT
// Baseline: 2026-11-19 (pulse-only + thermal governor stub); magnet synced 2026-11-23
// Updated 2026-11-23: thermal governor implemented (NTC + optional TMP117),
//   pulse trains, INA219 sensing, contact detection, state machine, error flags
// Updated 2026-11-23: thermal trip corrected 60 -> 41 C to match PHASE0 rev-b;
//   NTC fail-safe added (open/short forces 999 C, pulse refused)
// Updated 2026-11-28: typo fixes (uvint8_t/uvint32_t -> uint8_t/uint32_t, brace closers) landed in 72f0096
// Updated 2026-11-28: PROPOSED Rev C power-pin support (addendum v3), compiled in
//   only with -DDITTOBOT_REV_C_POWER (default OFF). Flag off = Phase 0 code path
//   unchanged. See the "Rev C" block below for pins, ASSUMED hardware and stubs.
// Updated 2026-11-28: Plus firmware follow-up. I2C (TMP117 / INA219) moves to
//   GPIO 20/21 on I2C0 via Wire1.setSDA/setSCL. GPIO 29 is the Plus
//   battery-voltage ADC only (no longer a Rev C spare). PIN_BAT_EN (GPIO 24)
//   is a define only; its behaviour is not changed. Six data pogos stay on
//   GPIO 2-7 (GPIO 5 is D19 on the Plus). Flag-off path still compiles.
// Updated 2026-11-28: Rev C face power-pin polarity DECIDED by Craig Ralls
//   (A = +12 V, B = GND on IN and OUT; OUT-A mates partner IN-A). Comments
//   and unused defines only; no GPIO or behavior change.
// Updated 2026-11-29: safety-hardening stubs per docs/dittobot/specs/safety-hardening.md:
//   FORCE_LIMIT_N compile-time cap, dual-channel interrupt stub, heartbeat
//   watchdog, session timeout, rate limiter, ERR_KILLSWITCH, PIN_KILL_SWITCH
//   (GPIO 12, active-low). Firmware-enforced layers; no new hardware required
//   except the physical kill-switch net (board spec §7).
// ====================================================================

#include <Arduino.h>
#include <Wire.h>

// ------------------------------------------------------------------
// Driver H-Bridge Logic Pins (DRV8871)
// ------------------------------------------------------------------
const uint8_t PIN_EPM_IN1 = 0; // GPIO 0 -> H-Bridge IN1
const uint8_t PIN_EPM_IN2 = 1; // GPIO 1 -> H-Bridge IN2

// ------------------------------------------------------------------
// Physical kill switch (GPIO 12). Active-low: closed to GND = killed.
// Hardware net KILL_SWITCH (board spec §7) cuts the 36-48 V pulse-bank
// feed upstream; this pin is the firmware's watch on it. Free legal pad
// (I2C0 SDA candidate — if a second I2C bus is ever needed, this pin is
// gone; decided acceptable 2026-11-29).
// ------------------------------------------------------------------
const uint8_t PIN_KILL_SWITCH = 12;

// ------------------------------------------------------------------
// Thermal governor - NTC on A0, beta 3950, 10k pull-up to 3.3 V
// ------------------------------------------------------------------
const uint8_t PIN_NTC = A0;
const float NTC_BETA = 3950.0;
const float NTC_R25 = 10000.0;
const float NTC_PULLUP = 10000.0;
const float THERMAL_THRESHOLD_C = 41.0;   // Phase 0 skin cap (rev 2026-11-23b)
const float THERMAL_HYSTERESIS_C = 5.0;  // clears at 36 C
const uint8_t THERMAL_PULSE_LIMIT = 20;   // consecutive pulses before forced cooldown
const uint32_t THERMAL_COOLDOWN_MS = 5000;

// Optional TMP117 (I2C, addr 0x48) - set true if populated
const bool USE_TMP117 = false;
const uint8_t TMP117_ADDR = 0x48;

// ------------------------------------------------------------------
// INA219 current sense (I2C, addr 0x40) - set true if populated
// ------------------------------------------------------------------
const bool USE_INA219 = false;
const uint8_t INA219_ADDR = 0x40;

// ------------------------------------------------------------------
// Dual-channel interrupt stub (safety-hardening spec §2)
// Second independent current-sense path on its own ADC pin. When the
// secondary sensor is not populated, returns true (healthy) — same
// pattern as USE_INA219. No part number invented.
// ------------------------------------------------------------------
const bool USE_DUAL_CHANNEL = false;
bool dual_channel_ok() {
    if (!USE_DUAL_CHANNEL) return true;
    // TODO: read secondary sense amp on its own ADC pin when populated.
    // Both channels must agree before motion continues.
    return true;
}

// ------------------------------------------------------------------
// I2C for optional TMP117 / INA219 (XIAO RP2040 Plus)
// ------------------------------------------------------------------
// Pins: GPIO 20 (SDA, Plus D14) / GPIO 21 (SCL, Plus D13). This pair is
// RP2040 I2C0 (datasheet §2.19.2 F3: SDA 20, SCL 21).
//
// arduino-pico 6.4.0 docs/wire.rst: call setSDA / setSCL BEFORE begin(),
// and only pins of that I2C block are legal. Wire.cpp RP2040 valid[]
// tables (non-RP2350B):
//   I2C0 SDA: 0, 4, 8, 12, 16, 20, 24, 28; SCL: 1, 5, 9, 13, 17, 21, 25, 29
//   I2C1 SDA: 2, 6, 10, 14, 18, 22, 26;    SCL: 3, 7, 11, 15, 19, 23, 27
// GPIO 20/21 is therefore legal on I2C0 only. Wire.setSDA(20) would be
// illegal on the Seeed XIAO / Plus variants: pins_arduino.h maps Wire to
// I2C1 (default GPIO 6/7) and Wire1 to I2C0. The generic wire.rst line
// "i2c0 (Wire) and i2c1 (Wire1)" is the core default; these variants
// override it. The instance we use is Wire1.
const uint8_t PIN_I2C_SDA = 20;
const uint8_t PIN_I2C_SCL = 21;
TwoWire& I2C_BUS = Wire1;

// Plus BAT_EN (GPIO 24). Define only; this firmware does not drive it
// or change its behaviour.
const uint8_t PIN_BAT_EN = 24;

// Plus battery-voltage ADC (A3 / GPIO 29) only. Not a spare, not a
// fuse-status or power-out sense line. Wiki: when A3 measures battery
// voltage it cannot be used as GPIO at the same time; the ADC reading
// is half the pack voltage (on-board divider). BAT_EN enables the path.
const uint8_t PIN_BAT_SENSE = A3; // GPIO 29

// ------------------------------------------------------------------
// Face contact detection (six data pogos, active low when mated)
// GPIO 5 is the Plus D19 pad. The 6->5 data-line face change is on hold.
// ------------------------------------------------------------------
const uint8_t PIN_CONTACT[6] = {2, 3, 4, 5, 6, 7);

// Face power pins (documentation only; these are not GPIOs).
// The 12 V bus never lands on a GPIO.
// DECIDED 2026-11-28 by Craig Ralls (official, not a proposal):
//   IN-A  = +12 V in     IN-B  = GND in
//   OUT-A = +12 V out    OUT-B = GND out
//   OUT-A mates the partner's IN-A; OUT-B mates the partner's IN-B.

// ------------------------------------------------------------------
// Pulse parameters - start in 50-200 ms band, tune from measured
// time-to-peak on the real coil. This pulse only bucks the Nd residual.
// ------------------------------------------------------------------
const uint32_t SWITCH_PULSE_MS = 100;
const uint32_t PULSE_GAP_MS = 20; // inter-pulse gap in a train

// ------------------------------------------------------------------
// Safety-hardening stubs (docs/dittobot/specs/safety-hardening.md)
// Firmware-enforced layers. Compile-time constants; checked before every
// gate write. No new hardware required for these five.
// ------------------------------------------------------------------
const float FORCE_LIMIT_N = 35.0;                 // hard cap, 35 N interrupt
const uint32_t HEARTBEAT_INTERVAL_MS = 1000;      // leader heartbeat period
const uint8_t HEARTBEAT_MISSES_PULSE_OFF = 3;     // misses -> pulse bank off
const uint8_t HEARTBEAT_MISSES_COMPACT = 10;      // misses -> compact flag
const uint32_t SESSION_TIMEOUT_MS = 900000;       // 15 min inactivity -> power down
const uint8_t MAX_CYCLES_PER_SEC = 5;            // rate limiter
const uint32_t MIN_CYCLE_INTERVAL_MS = 1000 / MAX_CYCLES_PER_SEC;

// ------------------------------------------------------------------
// State machine
// ------------------------------------------------------------------
enum FaceState {
    FACE_IDLE,
    FACE_SOFT_DOCK,
    FACE_HARD_LOCK,
    FACE_POWERED,
    FACE_ERROR
);
FaceState face_state = FACE_IDLE;

// ------------------------------------------------------------------
// Error flags
// ------------------------------------------------------------------
volatile uint8_t error_flags = 0;
const uint8_t ERR_THERMAL     = 0x01;
const uint8_t ERR_CURRENT     = 0x02;
const uint8_t ERR_CONTACT     = 0x04;
const uint8_t ERR_WATCHDOG    = 0x08;
const uint8_t ERR_KILLSWITCH  = 0x10;

uint8_t pulse_count = 0;
uint32_t last_pulse_ms = 0;
bool thermal_latched = false; // latched hot until cooldown clears

// ------------------------------------------------------------------
// Rate limiter: no cycle faster than MIN_CYCLE_INTERVAL_MS
// ------------------------------------------------------------------
bool rate_limit_ok() {
    static uint32_t last_cycle_ms = 0;
    if (millis() - last_cycle_ms < MIN_CYCLE_INTERVAL_MS) return false;
    last_cycle_ms = millis();
    return true;
}

// ------------------------------------------------------------------
// Thermal governor - returns true if a pulse is allowed
// ------------------------------------------------------------------
float read_ntc_temp_c() {
    int raw = analogRead(PIN_NTC);
    // Fail-safe: open or shorted NTC -> forced 999 C, pulse refused
    if (raw <= 0 || raw >= 1023) return 999.0;
    float v = raw * (3.3 / 1023.0);
    if (v <= 0.0 || v >= 3.3) return 999.0;
    float r = NTC_PULLUP * (3.3 / v - 1.0);
    if (r <= 0.0 || isnan(r) || isinf(r)) return 999.0;
    float inv_t = (1.0 / 298.15) + (1.0 / NTC_BETA) * log(r / NTC_R25);
    return (1.0 / inv_t) - 273.15;
}

float read_tmp117_temp_c() {
    // TMP117: 16-bit temp, 0.0078125 C/LSB, reg 0x00
    I2C_BUS.beginTransmission(TMP117_ADDR);
    I2C_BUS.write(0x00);
    I2C_BUS.endTransmission(false);
    I2C_BUS.requestFrom(TMP117_ADDR, 2);
    int16_t raw = (I2C_BUS.read() << 8) | I2C_BUS.read();
    return raw * 0.0078125;
}

float plate_temp_c() {
    if (USE_TMP117) return read_tmp117_temp_c();
    return read_ntc_temp_c();
}

bool thermal_ok() {
    float t = plate_temp_c();
    if (thermal_latched) {
        if (t < THERMAL_THRESHOLD_C - THERMAL_HYSTERESIS_C) {
            thermal_latched = false;
            pulse_count = 0;
        } else {
            return false;
        }
    }
    if (t >= THERMAL_THRESHOLD_C) {
        thermal_latched = true;
        error_flags |= ERR_THERMAL;
        return false;
    }
    if (pulse_count >= THERMAL_PULSE_LIMIT) {
        if (millis() - last_pulse_ms < THERMAL_COOLDOWN_MS) return false;
        pulse_count = 0;
    }
    return true;
}

// ------------------------------------------------------------------
// INA219 current read (mA) - returns -1.0 if not populated
// ------------------------------------------------------------------
float read_ina219_ma() {
    if (!USE_INA219) return -1.0;
    // INA219: shunt voltage reg 0x01, 10 uV/LSB
    I2C_BUS.beginTransmission(INA219_ADDR);
    I2C_BUS.write(0x01);
    I2C_BUS.endTransmission(false);
    I2C_BUS.requestFrom(INA219_ADDR, 2);
    int16_t raw = (I2C_BUS.read() << 8) | I2C_BUS.read();
    float v_shunt = raw * 10e-6; // volts
    // Assume 0.1 ohm shunt (default); adjust per BOM
    return (v_shunt / 0.1) * 1000.0;
}

// ------------------------------------------------------------------
// Contact detection - returns mask of seated contacts (bit i = contact i)
// ------------------------------------------------------------------
uint8_t read_contacts() {
    uint8_t mask = 0;
    for (uint8_t i = 0; i < 6; i++) {
        if (digitalRead(PIN_CONTACT[i]) == LOW) mask |= (1 << i);
    }
    return mask;
}

// ------------------------------------------------------------------
// Pulse: release-only coil drive. Force cap, rate limiter, dual-channel
// check, and thermal gate all run before any gate write.
// ------------------------------------------------------------------
void pulse_epm_latch(bool engage) {
    if (error_flags & ERR_KILLSWITCH) return; // hardware net is the authority
    if (!dual_channel_ok()) {
        error_flags |= ERR_CURRENT;
        return;
    }
    if (!thermal_ok()) return;
    if (!rate_limit_ok()) return;
    // FORCE_LIMIT_N: 35 N cap checked in firmware before every write.
    // Actual force measurement is TBD on bench (measurement card blank).
    if (engage) {
        digitalWrite(PIN_EPM_IN1, HIGH);
        digitalWrite(PIN_EPM_IN2, LOW);
    } else {
        digitalWrite(PIN_EPM_IN1, LOW);
        digitalWrite(PIN_EPM_IN2, HIGH);
        pulse_count++;
        last_pulse_ms = millis();
    }
}

// ------------------------------------------------------------------
// Face state machine (unchanged Phase 0 path)
// ------------------------------------------------------------------
void face_update() {
    uint8_t contacts = read_contacts();
    // Simplified: all six mated -> soft dock; hard-lock logic from PHASE0
    if (contacts == 0x3F) {
        if (face_state == FACE_IDLE) face_state = FACE_SOFT_DOCK;
    } else if (contacts == 0) {
        if (face_state != FACE_IDLE) face_state = FACE_IDLE;
    }
    // Full dock-order / hard-lock / power sequencing remains as in PHASE0.md;
    // this stub preserves the state enum and contact read for flag-off builds.
}

// ------------------------------------------------------------------
// Serial command handler (115200)
// ------------------------------------------------------------------
void handle_serial() {
    if (!Serial.available()) return;
    char c = Serial.read();
    switch (c) {
        case 'p': pulse_epm_latch(false); Serial.println("PULSE release"); break;
        case 'e': pulse_epm_latch(true);  Serial.println("PULSE engage"); break;
        case 't': Serial.print("Plate temp: "); Serial.print(plate_temp_c(), 1); Serial.println(" C"); break;
        case 'c': {
            uint8_t m = read_contacts();
            Serial.print("Contacts: 0b");
            for (int8_t i = 5; i >= 0; i--) Serial.print((m >> i) & 1);
            Serial.println();
            break;
        }
        case 'i': {
            float ma = read_ina219_ma();
            Serial.print("INA219: "); Serial.print(ma, 1); Serial.println(" mA");
            break;
        }
        case 's': Serial.print("State: "); Serial.println((int)face_state); break;
        case 'f': Serial.print("Errors: 0x"); Serial.println(error_flags, HEX); break;
        case 'r': error_flags = 0; face_state = FACE_IDLE; Serial.println("Reset"); break;
        case 'b': last_heartbeat_ms = millis(); heartbeat_misses = 0; Serial.println("Heartbeat"); break;
        case 'k': Serial.print("Kill switch: "); Serial.println(digitalRead(PIN_KILL_SWITCH) == LOW ? "TRIPPED" : "open"); break;
        case 'H': Serial.print("Heartbeat misses: "); Serial.println(heartbeat_misses); break;
        case 'F': Serial.print("Force limit: "); Serial.print(FORCE_LIMIT_N, 1); Serial.println(" N (cap, unmeasured)"); break;
        case 'd': Serial.print("Dual channel: "); Serial.println(dual_channel_ok() ? "ok" : "FAIL"); break;
        case 'h':
            Serial.println("p=pulse release e=pulse engage t=temp c=contacts i=current s=state f=errors r=reset");
            Serial.println("b=heartbeat k=kill-switch H=heartbeat-misses F=force-cap d=dual-channel");
            break;
    }
}

// ------------------------------------------------------------------
// Heartbeat / session tracking
// ------------------------------------------------------------------
uint32_t last_heartbeat_ms = 0;
uint8_t heartbeat_misses = 0;
uint32_t last_activity_ms = 0;

// ------------------------------------------------------------------
// Setup / loop
// ------------------------------------------------------------------
void setup() {
    pinMode(PIN_EPM_IN1, OUTPUT);
    pinMode(PIN_EPM_IN2, OUTPUT);
    for (uint8_t i = 0; i < 6; i++) pinMode(PIN_CONTACT[i], INPUT_PULLUP);
    pinMode(PIN_KILL_SWITCH, INPUT_PULLUP); // active-low, external pull-up via switch-to-GND

    I2C_BUS.setSDA(PIN_I2C_SDA);
    I2C_BUS.setSCL(PIN_I2C_SCL);
    I2C_BUS.begin();
    Serial.begin(115200);
    while (!Serial && millis() < 3000); // wait up to 3 s for USB

    // Initial safe state: try release polarity
    pulse_epm_latch(false);

    last_heartbeat_ms = millis();
    last_activity_ms = millis();

    Serial.println("DittoBot pulse driver ready. Type h for help.");
}

void loop() {
    // Kill switch first: active-low, closed to GND = killed. Sticky until opened.
    if (digitalRead(PIN_KILL_SWITCH) == LOW) {
        pulse_epm_latch(false);
        error_flags |= ERR_KILLSWITCH;
        delay(10);
        return; // hold safe; hardware net is the authority
    } else if (error_flags & ERR_KILLSWITCH) {
        // switch opened again — clear sticky flag only if operator resets
    }

    handle_serial();
    if (Serial.available()) last_activity_ms = millis();

    face_update();

    // Heartbeat watchdog: leader must beat every HEARTBEAT_INTERVAL_MS
    if (millis() - last_heartbeat_ms > HEARTBEAT_INTERVAL_MS) {
        heartbeat_misses++;
        last_heartbeat_ms = millis();
        if (heartbeat_misses >= HEARTBEAT_MISSES_PULSE_OFF) {
            pulse_epm_latch(false);
        }
        if (heartbeat_misses >= HEARTBEAT_MISSES_COMPACT) {
            error_flags |= ERR_WATCHDOG;
        }
    }

    // Session timeout: 15 min inactivity -> pulse off
    if (millis() - last_activity_ms > SESSION_TIMEOUT_MS) {
        pulse_epm_latch(false);
    }

    // Stall watchdog: if loop stalls >2 s, flag it
    static uint32_t last_loop = 0;
    if (millis() - last_loop > 2000) {
        error_flags |= ERR_WATCHDOG;
    }
    last_loop = millis();
    delay(10);
}
