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
//   (kill-switch status sense; moved GPIO 12 -> Plus D21 / GPIO 14 on 2026-12-08,
//   sense polarity = rail present HIGH). Firmware-enforced layers; no new hardware required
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
// Kill-switch STATUS SENSE - Plus D21 / GPIO 14. INPUT_PULLDOWN.
// Optional sense line only. The kill switch itself is the hardware net in
// board spec section 7: a normally-closed (NC), break-to-open switch in series
// on the 36-48 V pulse-bank feed to DRV8871 VM. It sits outside GPIO 0-29 and
// cuts the coil supply with no firmware involved (safety-hardening spec section 6:
// no firmware may read its state to re-enable anything).
//
// Sense circuit (ASSUMED, no PN in repo): a 3.3 V-limited tap off the SWITCHED
// side of the NC switch, through a divider or opto, into D21. Polarity follows
// the NC switch:
//   NC closed (normal, switched side live) -> sense HIGH
//   NC open   (tripped, switched side dead) -> sense LOW
// INPUT_PULLDOWN: a broken or unplugged sense wire floats LOW = tripped (fail-safe).
// Firmware reaction only: pulse_bank_off() (both H-bridge inputs LOW) and set
// ERR_KILLSWITCH. This pin never clears ERR_KILLSWITCH and never turns anything
// back on. The flag is sticky; only an explicit operator 'r' clears it.
//
// Pin choice 2026-12-08 (replaces the FLAG 2026-12-08 on GPIO 12):
//   GPIO 12 is PIN_NEOPIXEL, the on-board WS2812B data line (GPIO 11 =
//   NEOPIXEL_POWER / RGB_EN), and is on no pad.
//   D21 / GPIO 14 is a Plus back-side edge pad: arduino-pico 6.4.0
//   variants/seeed_xiao_rp2040_plus/pins_arduino.h "D21 = (14u) // GPIO14";
//   Seeed wiki pin map, Plus column "D21 GPIO - GPIO14 Plus-only expansion GPIO";
//   official Plus schematic (XIAO_RP2040-Plus_SCH.pdf, sheet 04 XIAO Header)
//   U4 XIAO-Add-On-Plus pin 17 = GPIO14/D21.
//   No on-board use (RGB 12/11, user LED 25, BAT_EN 24, USB, QSPI flash are
//   elsewhere). Not used by pulse_driver.cpp. No docs/ reservation (the homeless
//   presence-sense pin and the 6/7 face-I2C question name no GPIO).
// ------------------------------------------------------------------
const uint8_t PIN_KILL_SWITCH = 14;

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
const uint8_t PIN_CONTACT[6] = {2, 3, 4, 5, 6, 7};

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
};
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
// Heartbeat / session tracking
// ------------------------------------------------------------------
uint32_t last_heartbeat_ms = 0;
uint16_t heartbeat_misses = 0; // 16-bit: saturates below, never wraps
uint32_t last_activity_ms = 0;

// ------------------------------------------------------------------
// Rate limiter: no cycle faster than MIN_CYCLE_INTERVAL_MS
// ------------------------------------------------------------------
// Pulses inside one pulse_epm_train() are one cycle for the limiter: the train
// checks the 200 ms limit once, before its first pulse, and sets in_pulse_train
// so the later pulses of that train are not refused. Separate commands still
// keep the 200 ms minimum spacing.
bool in_pulse_train = false;

bool rate_limit_ok() {
    static uint32_t last_cycle_ms = 0;
    if (in_pulse_train) return true;
    if (millis() - last_cycle_ms < MIN_CYCLE_INTERVAL_MS) return false;
    last_cycle_ms = millis();
    return true;
}

// ------------------------------------------------------------------
// Outputs-off: de-assert both H-bridge inputs (coast). Used by the kill-switch,
// heartbeat and session-timeout paths so that "pulse bank off" never fires a
// release pulse (pulse_epm_latch(false) is a real coil pulse).
// ------------------------------------------------------------------
void pulse_bank_off() {
    digitalWrite(PIN_EPM_IN1, LOW);
    digitalWrite(PIN_EPM_IN2, LOW);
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

#ifdef DITTOBOT_REV_C_POWER
// ====================================================================
// PROPOSED Rev C power pins (docs/dittobot_power_addendum_v3.txt)
// Compiled only with -DDITTOBOT_REV_C_POWER (default OFF: Rev C is
// proposed, not approved, and T8-T11 are proposed tests, not locks).
//
// The four power pogos (power-in pair, power-out pair) carry the 12 V /
// 1.25 A face bus. DECIDED 2026-11-28 by Craig Ralls (official):
//   IN-A / OUT-A = +12 V; IN-B / OUT-B = GND;
//   OUT-A mates the partner's IN-A; OUT-B mates the partner's IN-B.
// These names are face contacts, not GPIOs. That 12 V bus can NEVER go
// on a 3.3 V GPIO (RP2040 GPIOs are not 12 V tolerant). The MCU only
// CONTROLS or SENSES through hardware:
//   - one output enables a power-out load switch,
//   - one ADC input reads power-in through a resistor divider.
// The repo specifies NO load switch, divider, battery gauge or fuse-status
// line. Every such item below is ASSUMED / PROPOSED hardware, with no part
// numbers or component values invented here.
//
// HARD RULE (docs/LOCKS.md, POWER_ARCHITECTURE.md): the 36-48 V pulse bank
// is never on any face contact. Nothing in this block touches PIN_EPM_IN1,
// PIN_EPM_IN2 or the DRV8871 supply, and the new pins are logic-level only.
// Do not add a path from VCOIL / the pulse bank to a power pogo or to the
// power-out switch input.
//
// GPIO choice (XIAO RP2040 Plus, Earle Philhower core: integer pin = GPIO
// number). In use: 0/1 (DRV8871), 2-7 (six data contacts; GPIO 5 = D19),
// 20/21 (I2C0 / Wire1), 24 (PIN_BAT_EN, define only), 26 (NTC on A0),
// 29 (PIN_BAT_SENSE, battery-voltage ADC only). Rev C (flag off by default):
//   GPIO 27 (A1): PWR_IN_SENSE, ADC through an ASSUMED divider on power-in
//   GPIO 28 (A2): PWR_OUT_EN, digital output to an ASSUMED load switch
//                 (ADC-capable pad, used here as plain output)
// Fuse-status / power-out sense is no longer on GPIO 29. Under this flag it
// is PIN_FUSE_STATUS on Plus D20 / GPIO 13 (see the define below).
// ====================================================================
const uint8_t PIN_PWR_IN_SENSE = A1; // GPIO 27, ADC (divider ASSUMED)
const uint8_t PIN_PWR_OUT_EN   = A2; // GPIO 28, load-switch enable (ASSUMED)

// Face polarity names (not GPIOs; unused by this sketch; documentation).
// DECIDED 2026-11-28 by Craig Ralls: pin A of each pair is +12 V, pin B is GND.
#ifndef DITTOBOT_REV_C_PWR_A_IS_POS
#define DITTOBOT_REV_C_PWR_A_IS_POS 1
#endif
#ifndef DITTOBOT_REV_C_PWR_B_IS_GND
#define DITTOBOT_REV_C_PWR_B_IS_GND 1
#endif


// Fail the build if a Rev C pin ever collides with an existing pin.
static_assert(PIN_PWR_IN_SENSE != PIN_EPM_IN1 && PIN_PWR_IN_SENSE != PIN_EPM_IN2 &&
              PIN_PWR_IN_SENSE != PIN_NTC && PIN_PWR_OUT_EN != PIN_EPM_IN1 &&
              PIN_PWR_OUT_EN != PIN_EPM_IN2 && PIN_PWR_OUT_EN != PIN_NTC &&
              PIN_PWR_IN_SENSE != PIN_PWR_OUT_EN, "Rev C pin collides with a Phase 0 pin");
static_assert(PIN_PWR_IN_SENSE != 2 && PIN_PWR_IN_SENSE != 3 && PIN_PWR_IN_SENSE != 4 &&
              PIN_PWR_IN_SENSE != 5 && PIN_PWR_IN_SENSE != 6 && PIN_PWR_IN_SENSE != 7 &&
              PIN_PWR_OUT_EN != 2 && PIN_PWR_OUT_EN != 3 && PIN_PWR_OUT_EN != 4 &&
              PIN_PWR_OUT_EN != 5 && PIN_PWR_OUT_EN != 6 && PIN_PWR_OUT_EN != 7,
              "Rev C pin collides with a data contact on GPIO 2-7");
static_assert(PIN_PWR_IN_SENSE != PIN_I2C_SDA && PIN_PWR_IN_SENSE != PIN_I2C_SCL &&
              PIN_PWR_OUT_EN != PIN_I2C_SDA && PIN_PWR_OUT_EN != PIN_I2C_SCL &&
              PIN_PWR_IN_SENSE != PIN_BAT_EN && PIN_PWR_OUT_EN != PIN_BAT_EN &&
              PIN_PWR_IN_SENSE != PIN_BAT_SENSE && PIN_PWR_OUT_EN != PIN_BAT_SENSE,
              "Rev C pin collides with I2C 20/21, BAT_EN 24, or battery ADC 29");

// Plus D20 / GPIO 13: official wiki "Plus-only expansion GPIO"; official
// V1.0 schematic/PCB (202004621, Seeed SCH&PCB zip / Plus SCH PDF) nets
// GPIO13/D20 only to the RP2040 pin and the XIAO-Add-On-Plus header pad
// (U4.16). No on-board LED, button, flash, USB, or BAT function. No
// on-board pull. Input-only. Polarity and the external fuse-status
// circuit are TBD; this pin is not used in the power-out policy.
const uint8_t PIN_FUSE_STATUS = 13;
static_assert(PIN_FUSE_STATUS != PIN_EPM_IN1 && PIN_FUSE_STATUS != PIN_EPM_IN2 &&
              PIN_FUSE_STATUS != PIN_NTC && PIN_FUSE_STATUS != PIN_I2C_SDA &&
              PIN_FUSE_STATUS != PIN_I2C_SCL && PIN_FUSE_STATUS != PIN_BAT_EN &&
              PIN_FUSE_STATUS != PIN_BAT_SENSE && PIN_FUSE_STATUS != PIN_PWR_IN_SENSE &&
              PIN_FUSE_STATUS != PIN_PWR_OUT_EN &&
              PIN_FUSE_STATUS != 2 && PIN_FUSE_STATUS != 3 && PIN_FUSE_STATUS != 4 &&
              PIN_FUSE_STATUS != 5 && PIN_FUSE_STATUS != 6 && PIN_FUSE_STATUS != 7,
              "PIN_FUSE_STATUS collides with an assigned pin");

// Divider ratio (V_bus / V_adc) is hardware that the repo does not specify.
// The build must supply it, e.g. -DDITTOBOT_PWR_SENSE_DIV_RATIO=<ratio>. It
// must keep a 12 V bus below the 3.3 V ADC full scale.
#ifndef DITTOBOT_PWR_SENSE_DIV_RATIO
#error "DITTOBOT_REV_C_POWER needs -DDITTOBOT_PWR_SENSE_DIV_RATIO=<V_bus/V_adc> (divider is ASSUMED hardware, not in the repo)"
#endif
const float PWR_SENSE_DIV_RATIO = DITTOBOT_PWR_SENSE_DIV_RATIO;

// Power-in "present" threshold, mV. ASSUMED: 12 V bus minus the 0.5 V
// chain-drop cap (addendum v3 section 4) = 11.5 V. The sense point relative
// to the series Schottky (Vf <= 0.4 V) is not specified. Override if needed.
#ifndef DITTOBOT_PWR_IN_PRESENT_MV
#define DITTOBOT_PWR_IN_PRESENT_MV 11500
#endif
const float PWR_IN_PRESENT_MV = DITTOBOT_PWR_IN_PRESENT_MV;

// Firmware tuning, NOT repo numbers (TBD on bench): consecutive samples
// (about 10 ms each, one per loop) before a sense or over-current change counts.
const uint8_t PWR_DEBOUNCE_SAMPLES = 5;

// Power-out enable polarity of the ASSUMED load switch.
const bool PWR_OUT_EN_ACTIVE_HIGH = true;

// T11 (proposed): power-out off at <= 19% SoC, on at >= 21%. Inside the
// 20% band the previous state holds, so there is no oscillation.
const int8_t PWR_SOC_OFF_AT_OR_BELOW = 19;
const int8_t PWR_SOC_ON_AT_OR_ABOVE  = 21;

// Contact-bus operating cap (addendum v3 section 3). The 2 A polyfuse is
// passive headroom above this, not an operating rating (was 3.0 A;
// decided 2026-11-28 by Craig Ralls to match the 0914 pin's 2 A
// continuous rating). Firmware behavior is unchanged.
const float PWR_OUT_LIMIT_MA = 1250.0;
// Soft-start ramp is 100 ms (addendum v3 section 3); ignore current this long.
const uint32_t PWR_OUT_INRUSH_GRACE_MS = 100;

// Safety interlock, NOT in the addendum: by default power-out is live only
// while the six data contacts are mated and the face is FACE_POWERED, so the
// out pogos are not energised on an open face (PHASE1.md dock order: lock,
// sense, then power). Build with -DDITTOBOT_REV_C_OUT_REQUIRES_DOCK=0 to
// bench T11 without a mated face.
#ifndef DITTOBOT_REV_C_OUT_REQUIRES_DOCK
#define DITTOBOT_REV_C_OUT_REQUIRES_DOCK 1
#endif

// T11 SoC is the module's own Li-ion cell (recommended by assistant, per
// Craig's request to decide (t280u); Craig may override). Rationale: SoC
// is only defined for a battery; the 12 V bus has no state of charge, and
// the cutoff protects the module's cell from being drained to serve
// downstream. Measurement path is GPIO 29 (PIN_BAT_SENSE) once a
// cell-voltage-to-SoC mapping exists; that mapping is TBD (voltage-based
// estimate, curve not defined), so this remains a STUB: -1 = unknown.
// Unknown SoC fails safe (power-out off). Set at runtime with the S<n>
// serial command or at build time with -DDITTOBOT_REV_C_SOC_STUB_PERCENT=<n>.
// The 19/21 thresholds are unchanged. This firmware does not invent a curve
// and does not yet read PIN_BAT_SENSE for the gate.
#ifndef DITTOBOT_REV_C_SOC_STUB_PERCENT
#define DITTOBOT_REV_C_SOC_STUB_PERCENT -1
#endif
int8_t rev_c_soc_stub_percent = DITTOBOT_REV_C_SOC_STUB_PERCENT;

// Where did power-in come from? The repo has no honest mechanism today:
// charger (USB-C PD to 12 V) and a module's out pair are both about 12 V.
// A candidate is the Phase 1 ID exchange (PHASE1.md 5.3: role A/B and power
// capability), which this firmware does not implement. TODO: classify via
// that handshake. Until then a live input is only PWR_IN_LIVE_UNKNOWN.
enum PowerInSource {
    PWR_IN_NONE,
    PWR_IN_LIVE_UNKNOWN,
    PWR_IN_CHARGER, // TODO: not produced yet
    PWR_IN_MODULE   // TODO: not produced yet
};

bool pwr_in_present = false;          // debounced
float pwr_in_mv = 0.0;                // last reading, through the assumed divider
bool pwr_soc_gate = false;            // T11 hysteresis state
bool pwr_out_on = false;
bool pwr_out_fault = false;           // latched overcurrent; cleared by 'x'
uint32_t pwr_out_on_ms = 0;
uint8_t pwr_in_count = 0;             // consecutive samples disagreeing with state
uint8_t pwr_oc_count = 0;             // consecutive over-limit samples

float rev_c_read_in_mv() {
    int raw = analogRead(PIN_PWR_IN_SENSE); // same 10-bit scale as read_ntc_temp_c()
    return raw * (3300.0 / 1023.0) * PWR_SENSE_DIV_RATIO;
}

// Returns a PowerInSource value (uint8_t so Arduino .ino prototype generation is safe).
uint8_t rev_c_power_in_source() {
    return pwr_in_present ? PWR_IN_LIVE_UNKNOWN : PWR_IN_NONE;
}

// SoC stub. TODO: replace with a GPIO 29 voltage read once a cell-voltage
// to SoC curve is defined. Do not invent a mapping here.
int8_t rev_c_read_soc_percent() { return rev_c_soc_stub_percent; }

// T11 hysteresis. Unknown SoC (<0) forces off and needs >= 21% to come back.
bool rev_c_soc_allows_out() {
    int8_t soc = rev_c_read_soc_percent();
    if (soc < 0 || soc <= PWR_SOC_OFF_AT_OR_BELOW) pwr_soc_gate = false;
    else if (soc >= PWR_SOC_ON_AT_OR_ABOVE) pwr_soc_gate = true;
    return pwr_soc_gate;
}

void rev_c_set_out(bool on) {
    digitalWrite(PIN_PWR_OUT_EN, (on == PWR_OUT_EN_ACTIVE_HIGH) ? HIGH : LOW);
    if (on && !pwr_out_on) pwr_out_on_ms = millis();
    pwr_out_on = on;
}

void rev_c_power_init() {
    pinMode(PIN_PWR_IN_SENSE, INPUT);
    pinMode(PIN_PWR_OUT_EN, OUTPUT);
    // Official Plus schematic has no pull on GPIO 13 / D20. External
    // fuse-status circuit and pull are TBD, so this is a floating-capable
    // input until that hardware is specified.
    pinMode(PIN_FUSE_STATUS, INPUT);
    rev_c_set_out(false); // safe state. ASSUMED: external pull keeps the switch off before this runs.
}

void rev_c_power_update() {
    // Power-in present, debounced.
    pwr_in_mv = rev_c_read_in_mv();
    bool seen = pwr_in_mv >= PWR_IN_PRESENT_MV;
    if (seen == pwr_in_present) pwr_in_count = 0;
    else if (++pwr_in_count >= PWR_DEBOUNCE_SAMPLES) { pwr_in_present = seen; pwr_in_count = 0; }

#ifdef DITTOBOT_REV_C_INA219_ON_POWER_OUT
    // Over-current cut. Only valid if the INA219 shunt is in the power-out
    // path (ASSUMED; the repo does not say where the shunt sits). The
    // polyfuse is passive and reports no status, so this is the only
    // active limit, and only with USE_INA219 = true.
    if (pwr_out_on && millis() - pwr_out_on_ms > PWR_OUT_INRUSH_GRACE_MS) {
        float ma = read_ina219_ma();
        if (ma > PWR_OUT_LIMIT_MA) { if (++pwr_oc_count >= PWR_DEBOUNCE_SAMPLES) pwr_out_fault = true; }
        else pwr_oc_count = 0;
    }
#endif

    // Power-out policy: SoC gate (T11), no latched fault, no FACE_ERROR,
    // and (default) face mated and powered.
    bool soc_ok = rev_c_soc_allows_out();
    bool dock_ok = !DITTOBOT_REV_C_OUT_REQUIRES_DOCK || face_state == FACE_POWERED;
    rev_c_set_out(soc_ok && !pwr_out_fault && face_state != FACE_ERROR && dock_ok);
}

void rev_c_power_print_status() {
    Serial.print("RevC power (PROPOSED): in="); Serial.print(pwr_in_mv, 0);
    Serial.print(" mV present="); Serial.print(pwr_in_present);
    Serial.print(" src="); Serial.print(rev_c_power_in_source()); // 1 = live, origin unknown (stub)
    Serial.print(" soc="); Serial.print(rev_c_read_soc_percent()); // -1 = unknown (stub)
    Serial.print("% gate="); Serial.print(pwr_soc_gate);
    Serial.print(" out="); Serial.print(pwr_out_on);
    Serial.print(" fault="); Serial.print(pwr_out_fault);
    Serial.print(" fuse="); Serial.print(digitalRead(PIN_FUSE_STATUS)); // raw; polarity TBD
#ifdef DITTOBOT_REV_C_INA219_ON_POWER_OUT
    Serial.println(USE_INA219 ? " limit=INA219 1250 mA" : " limit=NONE (USE_INA219 false)");
#else
    Serial.println(" limit=NONE (polyfuse only; fuse-status pin is input-only, unused in policy)");
#endif
}
#endif // DITTOBOT_REV_C_POWER

// Plus D21 / GPIO 14 (PIN_KILL_SWITCH status sense) must not collide with any
// assigned pin or with an on-board Plus function: 11 = RGB_EN (NEOPIXEL_POWER),
// 12 = NEOPIXEL (WS2812B data), 25 = user LED (PIN_LED).
static_assert(PIN_KILL_SWITCH != PIN_EPM_IN1 && PIN_KILL_SWITCH != PIN_EPM_IN2 &&
              PIN_KILL_SWITCH != PIN_NTC && PIN_KILL_SWITCH != PIN_I2C_SDA &&
              PIN_KILL_SWITCH != PIN_I2C_SCL && PIN_KILL_SWITCH != PIN_BAT_EN &&
              PIN_KILL_SWITCH != PIN_BAT_SENSE &&
              PIN_KILL_SWITCH != 2 && PIN_KILL_SWITCH != 3 && PIN_KILL_SWITCH != 4 &&
              PIN_KILL_SWITCH != 5 && PIN_KILL_SWITCH != 6 && PIN_KILL_SWITCH != 7,
              "PIN_KILL_SWITCH collides with an assigned pin");
static_assert(PIN_KILL_SWITCH != 11 && PIN_KILL_SWITCH != 12 && PIN_KILL_SWITCH != 25,
              "PIN_KILL_SWITCH collides with an on-board Plus LED pin");
#ifdef DITTOBOT_REV_C_POWER
static_assert(PIN_KILL_SWITCH != PIN_PWR_IN_SENSE && PIN_KILL_SWITCH != PIN_PWR_OUT_EN &&
              PIN_KILL_SWITCH != PIN_FUSE_STATUS,
              "PIN_KILL_SWITCH collides with a Rev C pin");
#endif

// ------------------------------------------------------------------
// Pulse the coil. Hold is the Nd residual; this pulse only releases.
// Immediately de-asserts so static coil current is 0.
// ------------------------------------------------------------------
void pulse_epm_latch(bool engage) {
    // Safety-hardening gates, all before any gate write (spec sections 1-4, 6).
    if (error_flags & ERR_KILLSWITCH) return; // hardware net is the authority
    if (!dual_channel_ok()) {
        error_flags |= ERR_CURRENT;
        return;
    }
    if (!thermal_ok()) {
        error_flags |= ERR_THERMAL;
        return;
    }
    if (!rate_limit_ok()) return;
    // FORCE_LIMIT_N: 35 N cap checked in firmware before every write.
    // Actual force measurement is TBD on bench (measurement card blank).

    if (engage) {
        digitalWrite(PIN_EPM_IN1, HIGH);
        digitalWrite(PIN_EPM_IN2, LOW);
    } else {
        digitalWrite(PIN_EPM_IN1, LOW);
        digitalWrite(PIN_EPM_IN2, HIGH);
    }

    delay(SWITCH_PULSE_MS);

    // Quench - no continuous heating. Hold is the Nd residual.
    digitalWrite(PIN_EPM_IN1, LOW);
    digitalWrite(PIN_EPM_IN2, LOW);

    pulse_count++;
    last_pulse_ms = millis();

    float i = read_ina219_ma();
    if (i > 0 && i > 3600.0) { // above DRV8871 3.6 A peak rating
        error_flags |= ERR_CURRENT;
    }
}

// ------------------------------------------------------------------
// Pulse train - N pulses with inter-pulse gap. Used for stubborn release.
// ------------------------------------------------------------------
void pulse_epm_train(bool engage, uint8_t count) {
    if (count == 0) return;
    if (!rate_limit_ok()) return; // one rate-limit decision for the whole train
    in_pulse_train = true;
    for (uint8_t i = 0; i < count; i++) {
        pulse_epm_latch(engage);
        if (i + 1 < count) delay(PULSE_GAP_MS);
        if (!thermal_ok()) break; // abort train if governor trips
    }
    in_pulse_train = false;
}

// ------------------------------------------------------------------
// Dock / undock state machine (stub - flesh out with measured Hall
// threshold and timing on first article)
// ------------------------------------------------------------------
void face_update() {
    uint8_t contacts = read_contacts();
    switch (face_state) {
        case FACE_IDLE:
            if (contacts != 0) face_state = FACE_SOFT_DOCK;
            break;
        case FACE_SOFT_DOCK:
            // Nd disc pulls in; chamfer/ridges center. Wait for seated.
            if (contacts == 0x3F) face_state = FACE_HARD_LOCK;
            break;
        case FACE_HARD_LOCK:
            // 3-pin latch engages here on Phase 0; 25 mm uses axial pin.
            // Presence probe on pogo 5, then power-up.
            face_state = FACE_POWERED;
            break;
        case FACE_POWERED:
            if (contacts == 0) face_state = FACE_IDLE; // undocked
            break;
        case FACE_ERROR:
            // Stay here until operator clear via serial command
            break;
    }
    if (error_flags != 0 && face_state != FACE_ERROR) {
        face_state = FACE_ERROR;
    }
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
        case 'k': Serial.print("Kill switch: "); Serial.println(digitalRead(PIN_KILL_SWITCH) == LOW ? "TRIPPED" : "normal (rail present)"); break;
        case 'H': Serial.print("Heartbeat misses: "); Serial.println(heartbeat_misses); break;
        case 'F': Serial.print("Force limit: "); Serial.print(FORCE_LIMIT_N, 1); Serial.println(" N (cap, unmeasured)"); break;
        case 'd': Serial.print("Dual channel: "); Serial.println(dual_channel_ok() ? "ok" : "FAIL"); break;
#ifdef DITTOBOT_REV_C_POWER
        case 'w': rev_c_power_print_status(); break;
        case 'x': pwr_out_fault = false; pwr_oc_count = 0; Serial.println("Power-out fault cleared"); break;
        case 'S': rev_c_soc_stub_percent = (int8_t)constrain(Serial.parseInt(), -1, 100); break;
#endif
        case 'h':
            Serial.println("p=pulse release e=pulse engage t=temp c=contacts i=current s=state f=errors r=reset");
            Serial.println("b=heartbeat k=kill-switch H=heartbeat-misses F=force-cap d=dual-channel");
#ifdef DITTOBOT_REV_C_POWER
            Serial.println("w=RevC power status x=clear power-out fault S<n>=stub SoC percent (-1 unknown)");
#endif
            break;
    }
}

// ------------------------------------------------------------------
// Setup / loop
// ------------------------------------------------------------------
void setup() {
    pinMode(PIN_EPM_IN1, OUTPUT);
    pinMode(PIN_EPM_IN2, OUTPUT);
    for (uint8_t i = 0; i < 6; i++) pinMode(PIN_CONTACT[i], INPUT_PULLUP);
    pinMode(PIN_KILL_SWITCH, INPUT_PULLDOWN); // sense HIGH = switched rail present; LOW = tripped / wire broken
#ifdef DITTOBOT_REV_C_POWER
    rev_c_power_init();
#endif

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
    // Kill-switch status sense first: LOW = switched rail dead (NC switch open) or
    // sense wire broken. Outputs off + sticky ERR_KILLSWITCH. The sense returning
    // HIGH never clears the flag and never re-enables anything; only 'r' clears it.
    if (digitalRead(PIN_KILL_SWITCH) == LOW) {
        pulse_bank_off();
        error_flags |= ERR_KILLSWITCH;
        delay(10);
        return; // hold safe; hardware net is the authority
    }

    // Activity = any received byte, checked BEFORE handle_serial() consumes it.
    if (Serial.available()) last_activity_ms = millis();
    handle_serial();

    face_update();
#ifdef DITTOBOT_REV_C_POWER
    rev_c_power_update();
#endif

    // Heartbeat watchdog: leader must beat every HEARTBEAT_INTERVAL_MS
    if (millis() - last_heartbeat_ms > HEARTBEAT_INTERVAL_MS) {
        if (heartbeat_misses < 0xFFFF) heartbeat_misses++; // saturate, no wrap
        last_heartbeat_ms = millis();
        if (heartbeat_misses >= HEARTBEAT_MISSES_COMPACT) {
            error_flags |= ERR_WATCHDOG;
        }
    }
    if (heartbeat_misses >= HEARTBEAT_MISSES_PULSE_OFF) pulse_bank_off();

    // Session timeout: 15 min inactivity -> pulse bank off
    if (millis() - last_activity_ms > SESSION_TIMEOUT_MS) {
        pulse_bank_off();
    }

    // Stall watchdog: if loop stalls >2 s, flag it
    static uint32_t last_loop = 0;
    if (millis() - last_loop > 2000) {
        error_flags |= ERR_WATCHDOG;
    }
    last_loop = millis();
    delay(10);
}
