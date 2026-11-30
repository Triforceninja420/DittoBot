# Board revision spec — GPIO 5, I2C clash, pin and power constraints

Status: **LOCKED platform** — Seeed Studio XIAO RP2040 Plus (2026-11-28, Decided by Craig Ralls). Remaining hardware (divider, load switch, polyfuse PN, buck and ideal-diode PNs) is still **PROPOSED**. Nothing here changes a locked Phase 0 number or face geometry. The five-data-line face change is **on hold**; six data pogos stay on GPIO 2–7 (GPIO 5 via D19).  
Author: Craig Ralls  
Date: **2026-11-28**  
Parent: Phase 0 face rev **2026-11-23b**; GPIO facts in [`HARDWARE_MAPPING.md` §7](HARDWARE_MAPPING.md#7-open-hardware-issues-xiao-rp2040-gpio).

The firmware previously targeted the standard Seeed Studio XIAO RP2040; it has since been remapped for the locked Plus. The 25 mm BOM (`bom/bom_netlist.txt`, [`BILL_OF_MATERIALS.md`](dittobot/BILL_OF_MATERIALS.md)) was later retargeted to the same Plus (SKU 100059977, 2026-11-28, t282u). Two firmware-versus-board facts, already documented in HARDWARE_MAPPING §7, were the reason this file was written:

1. GPIO 5 is a data-contact pin in firmware, but is not brought out on the standard XIAO RP2040.
2. GPIO 6 and 7 are both data-contact pins and the standard board's default I2C `Wire` pins. On that previous platform, GPIO 29 was the only spare pad, and with Rev C power compiled in it was already reserved.

**Resolution (2026-11-28, Decided by Craig Ralls):** the **XIAO RP2040 Plus** is the **LOCKED** logic-board platform. GPIO 5 is exposed as **D19**, which resolves the unexposed-pin issue and keeps the six data lines. I2C is on **D14 / D13 = GPIO 20 / 21**, a legal RP2040 I2C0 pair (SDA 20, SCL 21), used in firmware as `Wire1` (see §2.3). The Pico, Pico W, custom-carrier, and five-data-line options are **superseded** (not chosen); the 6→5 data-line face change remains **on hold**. Firmware now remaps I2C and treats GPIO 29 as the battery-voltage ADC only. Verified pin numbers, a constraints table, a proposed per-module power path (§6), and flagged items follow.

---

## 1. GPIO 5 is not pinned out on the standard XIAO RP2040

`firmware/pulse_driver.cpp` declares `PIN_CONTACT[6] = {2, 3, 4, 5, 6, 7}` for the six data pogos, so contact index 3 (the fourth data contact) is **GPIO 5**. Presence detection is active-low. The hard-lock mask is `0x3F` (all six bits). That is presence detection, not a power path ([`PHASE0.md`](PHASE0.md), Six data pogo contacts).

### 1.1 Verified pinouts

**Seeed Studio XIAO RP2040** (the standard board; previous platform, superseded 2026-11-28), official wiki, [Getting Started with Seeed Studio XIAO RP2040 Series](https://wiki.seeedstudio.com/XIAO-RP2040/) (curl 200, 2026-11-28). The standard board uses the common 14-pin XIAO footprint, **11 GPIO pins** and three power pins, form factor **21 × 17.8 mm**. The wiki pin map (column "XIAO RP2040") is:

| XIAO pad | Function label (wiki) | RP2040 GPIO | Notes |
| :---- | :---- | :---- | :---- |
| D0 / A0 | GPIO26 | **26** | ADC0. Firmware NTC (`PIN_NTC = A0`) |
| D1 / A1 | GPIO27 | **27** | ADC1. Rev C `PWR_IN_SENSE` (when compiled in) |
| D2 / A2 | GPIO28 | **28** | ADC2. Rev C `PWR_OUT_EN` (when compiled in) |
| D3 / A3 | GPIO29 | **29** | ADC3. On the standard board this was the only spare pad; on the locked Plus it is the battery-voltage ADC (not a spare) |
| D4 | SDA0, GPIO6 | **6** | Data contact index 4; default I2C data on this board |
| D5 | SCL0, GPIO7 | **7** | Data contact index 5; default I2C clock on this board |
| D6 | TX, GPIO0 | **0** | DRV8871 IN1 |
| D7 | RX, GPIO1 | **1** | DRV8871 IN2 |
| D8 | SCK, GPIO2 | **2** | Data contact index 0 |
| D9 | MISO, GPIO4 | **4** | Data contact index 2 |
| D10 | MOSI, GPIO3 | **3** | Data contact index 1 |
| D11 | — | — | Wiki: "Not available as an external pin" |

There is **no GPIO 5 pad** on the standard XIAO RP2040. The exposed GPIOs are **0, 1, 2, 3, 4, 6, 7, 26, 27, 28, 29**. That matches the Earle Philhower `pins_arduino.h` list already cited in HARDWARE_MAPPING §7 (D0–D10 map to 26, 27, 28, 29, 6, 7, 0, 1, 2, 4, 3 — no 5).

The same wiki table has a Plus column: **D19 = GPIO5** is listed as "Plus-only expansion GPIO". The standard board does not have D19. The Plus is the locked platform (§1.2, §4).

Wiki I2C naming vs. the RP2040: the wiki labels D4/D5 "SDA0 / SCL0" and "I2C0". The RP2040 function-select table assigns **I2C1 SDA / I2C1 SCL** to GPIO 6 / 7 (see §2.2). That is a documentation name clash, not a second pin map. The hardware mux is I2C1. Flagged, not guessed.

**Raspberry Pi Pico**, official [Pico Datasheet](https://datasheets.raspberrypi.com/pico/pico-datasheet.pdf) (curl 200, 2026-11-28; Release 22, build date 19/11/2026) and official [Pico Rev3 pinout](https://datasheets.raspberrypi.com/Pico-R3-A4-Pinout.pdf) (curl 200). Mechanical specification: a **51 × 21 mm**, 1 mm thick, 40-pin DIP-style PCB exposing **26** multi-function 3.3 V GPIO. §2.1 lists the GPIOs used for internal board functions as **GPIO 29** (ADC3, VSYS/3), **GPIO 25** (user LED), **GPIO 24** (VBUS sense), and **GPIO 23** (SMPS power-save). The remaining user GPIOs on the 40-pin edge are therefore **GPIO 0–22 and 26–28**, which **includes GPIO 5**. The official pinout diagram labels **GP5 on physical pin 7** (left edge, USB at the top; pin 1 = GP0, pin 6 = GP4, pin 7 = GP5, pin 9 = GP6, pin 10 = GP7).

**Raspberry Pi Pico W**, official [Pico W Datasheet](https://datasheets.raspberrypi.com/picow/pico-w-datasheet.pdf) (curl 200; Release 8, build date 19/11/2026) and official [Pico W pinout](https://datasheets.raspberrypi.com/picow/pico-w-pinout.pdf) (curl 200). Mechanical specification: 51 mm × 21 mm × 1 mm. §2.1 internal functions: **GPIO 29** (wireless SPI CLK / ADC3 VSYS/3), **GPIO 25** (wireless SPI CS), **GPIO 24** (wireless SPI data/IRQ), **GPIO 23** (wireless power-on). User GPIOs on the 40-pin edge are again **GPIO 0–22 and 26–28**, which **includes GPIO 5**. The official Pico W pinout diagram also labels **GP5 on physical pin 7**.

RP2040 I/O on all of these boards is **3.3 V**. The 12 V / 1.25 A face bus must not be wired to a GPIO (firmware Rev C comment; [`PHASE0.md`](PHASE0.md)).

### 1.2 LOCKED platform — Seeed Studio XIAO RP2040 Plus (2026-11-28, Decided by Craig Ralls)

Keep the committed six data pogos. On the Plus, **GPIO 5 is on D19** (official wiki pin map, Plus column: "D19 GPIO — GPIO5 Plus-only expansion GPIO"). Contact index 3 is wired to D19. `PIN_CONTACT` remains `{2, 3, 4, 5, 6, 7}`; the firmware comment now names D19. The 6→5 data-line face change is on hold and is not done here.

The Plus keeps the same **21 × 17.8 mm** outline as the standard XIAO (wiki and product page).

### 1.3 Verified Plus facts (wiki and product page, curl 200 on 2026-11-28)

Sources: [Getting Started with Seeed Studio XIAO RP2040 Series](https://wiki.seeedstudio.com/XIAO-RP2040/) and the [Seeed store page](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html). Only facts found on those pages (or the RP2040 datasheet, for the I2C mux) are stated as verified. Craig's listed specs are checked against them below.

| Claim | Verified? | Source / note |
| :---- | :---- | :---- |
| GPIO 5 on D19 | **Yes** | Wiki pin map, Plus column |
| Second I2C on D13/D14 = GPIO 21/20 | **Yes**, with a naming clash | Wiki: D13 = SCL1 = GPIO 21, D14 = SDA1 = GPIO 20 ("Plus-only I2C1"). RP2040 datasheet §2.19.2 F3: **GPIO 20 = I2C0 SDA**, **GPIO 21 = I2C0 SCL**. That is a legal I2C0 pair (SDA 20, SCL 21). Seeed's "I2C1" label is the board's second I2C, not the RP2040 I2C1 block. Same kind of name clash as D4/D5 "I2C0" actually being RP2040 I2C1 |
| 21 × 17.8 mm | **Yes** | Wiki and product page |
| 26 digital pins | **Yes** | Wiki / product: Digital Pin × 26 (11 common + 15 extra pads). Product/wiki also list "GPIO Pin x29" as a pad-count figure that includes power/other pads; the digital-I/O figure is 26 |
| Onboard PMIC with Li-ion charging; BAT+, BAT− | **Yes** | Wiki and product page (onboard PMIC, BAT+, BAT−, BAT-to-3V3 backflow protection, charge LED) |
| BAT_EN on GPIO 24 | **Yes** | Wiki pin map: "BAT_EN Battery Enable — GPIO24". Product page: "GPIO24 (BAT_EN) is used to enable the battery sensing circuit" |
| GPIO 29 battery-voltage ADC | **Yes** | Product page: "GPIO29 (A3) reads the battery voltage through the ADC". Wiki: an analog switch controlled by GPIO24/BAT_EN connects the battery measurement signal or another analog input to **A3 (GPIO29)**; "When the A3 pin is used as an ADC input to measure the battery voltage, it cannot be used as a general-purpose I/O pin at the same time." Wiki also: the ADC reading is half the battery voltage (on-board divider) |
| 2 MB flash, 264 KB SRAM, dual M0+ at up to 133 MHz | **Yes** | Wiki and product page |
| Official operating temperature **−20 to 70 °C** | **Yes** | product page | Seeed store page, 2026-11-28. The wiki specification table lists **−40 °C to 85 °C**; that figure is **noted and is not the official rating**. |
| 5 V pad | **USB 5 V power in/out (VBUS)** | Official wiki [Pin Map](https://wiki.seeedstudio.com/XIAO-RP2040/#pin-map): the **5V** pad is **VBUS**, described as **"USB 5 V power input/output"** (same wording on the standard XIAO and Plus columns). Earlier "PMIC / charger INPUT" language for this pad is **superseded (2026-11-28)**. Backfeed to/from USB is possible (see §6). |
| Li-ion cell (BAT+ / BAT−) **3.7–4.2 V** | **Yes**, wiki | Wiki: "Input Voltage (BAT): 3.7V ~ 4.2 V". **5 V must not be applied to the cell.** Product page "Input Voltage (BAT): 5V" is not treated as a cell voltage, and is not used as a confirmed charger-input rating for the 5 V pad. |
| Price | **Both listed** | Seeed store, 2026-11-28: USD **$4.90** (China / Germany warehouse), USD **$5.99** (United States warehouse). Visible price USD $4.90. SKU 100059977 |

**GPIO 29 conflict — resolved in firmware (2026-11-28).** GPIO 29 (A3) is the Plus **battery-voltage ADC only** (`PIN_BAT_SENSE`). It is no longer a Rev C spare, fuse-status, or power-out sense line. Wiki: when A3 measures battery voltage it cannot be used as GPIO at the same time; the ADC reading is half the pack voltage. `PIN_BAT_EN` (GPIO 24) is a **define only**; this firmware does not drive it. Do not put 12 V on GPIO 29. The fuse-status input is now **Plus D20 / GPIO 13** (`PIN_FUSE_STATUS`, Rev C flag only); see §3.1 and HARDWARE_MAPPING §7.

### 1.4 Superseded options (not chosen)

- **Raspberry Pi Pico / Pico W**, and a **custom RP2040 carrier**, remain technically capable of bringing GPIO 5 out (Pico/Pico W: GP5 on physical pin 7; a custom carrier can pin out GPIO 5). They are **superseded** by the Plus choice. The Pico / Pico W **51 × 21 mm** outline still does not fit inside a 25 mm cell; that mechanical fact is unchanged and is why those boards were a poor in-cell fit.
- **Option B (five data lines)** is **superseded, not chosen**. It would have changed `PIN_CONTACT[6]`, the `0x3F` mask, and the committed six-pogo hex ring. Not done.

---

## 2. GPIO 6/7 I2C clash; GPIO 29 on the standard (previous) board, and on the Plus

Optional sensors in `firmware/pulse_driver.cpp`:

- **TMP117**, I2C address 0x48, `USE_TMP117` default **`false`**.
- **INA219**, I2C address 0x40, `USE_INA219` default **`false`**.

On the standard XIAO (and as the Plus variant default for `Wire`), default `Wire` is I2C1 at SDA = GPIO 6, SCL = GPIO 7 (`pins_arduino.h`; `bom/bom_netlist.txt` nets `FACE_SDA` / `FACE_SCL`). Those pins are also data contact indices 4 and 5.

Firmware now moves the sensors to **GPIO 20/21 on `Wire1` (I2C0)**. The sensors remain **optional and default off**. The NTC on A0 (GPIO 26) is the default thermal path when the TMP117 is off. GPIO 6 and 7 stay data contacts.

### 2.1 What is free on the standard (previous) board

HARDWARE_MAPPING §7 already walked the pads this board exposes (0–4, 6, 7, 26–29):

- With Rev C off, the only legal I2C pair that avoids the data contacts, the DRV8871 (GPIO 0/1), and the NTC is **GPIO 28 (SDA) + GPIO 29 (SCL)** on I2C0.
- With Rev C on, GPIO 28 is `PWR_OUT_EN` and GPIO 29 is the reserved spare, so **there is no free legal I2C pair on this board**.

GPIO 29 is not a drop-in substitute for GPIO 5 on the standard XIAO (it is not GPIO 5). On the **locked Plus**, GPIO 29 is the battery-voltage ADC (`PIN_BAT_SENSE`); firmware no longer treats it as a spare.

### 2.2 RP2040 I2C0 / I2C1 pin mux (official datasheet)

Source: [RP2040 Datasheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf), §2.19.2 Function Select, column **F3** (curl 200, 2026-11-28; the datasheet TOC places §2.19 GPIO at p. 230). Each GPIO can have only one function selected at a time.

| Block | SDA (F3) | SCL (F3) |
| :---- | :---- | :---- |
| **I2C0** | 0, 4, 8, 12, 16, 20, 24, 28 | 1, 5, 9, 13, 17, 21, 25, 29 |
| **I2C1** | 2, 6, 10, 14, 18, 22, 26 | 3, 7, 11, 15, 19, 23, 27 |

This is the same pair list already cited from arduino-pico 6.4.0 in HARDWARE_MAPPING §7. On that core, `Wire` is I2C1 and `Wire1` is I2C0.

### 2.3 Pins a revised board should free for I2C (PROPOSED, not assigned)

A revised board that keeps the existing assignments (data 2–7, DRV8871 on 0/1, NTC on 26, Rev C 27/28, spare 29) must bring out a legal pair that does **not** use any of those GPIOs.

Pairs that are legal in §2.2 and free of those assignments:

- **I2C0:** SDA/SCL **8/9**, **12/13**, **16/17**, **20/21**, or **24/25**. (0/1 are DRV8871; 4/5 are data; 28/29 are Rev C out-enable and spare.)
- **I2C1:** SDA/SCL **10/11**, **14/15**, **18/19**, or **22/23**. (2/3, 6/7 are data; 26 is the NTC; 27 is `PWR_IN_SENSE`.)

**On the locked Plus**, the board already brings out a free legal pair: **I2C0 on GPIO 20 (SDA) + GPIO 21 (SCL)** (wiki D14 / D13; RP2040 F3). That pair does not collide with data 2–7, DRV8871 0/1, the NTC on 26, or Rev C 27/28. **Firmware now uses that pair.** On the Seeed XIAO and Plus `pins_arduino.h` variants, `Wire` is I2C1 (default GPIO 6/7) and `Wire1` is I2C0, so the sketch calls `Wire1.setSDA(20)` / `Wire1.setSCL(21)` before `begin()` and talks to TMP117 / INA219 on `Wire1` (`I2C_BUS`). The generic arduino-pico 6.4.0 `docs/wire.rst` line "i2c0 (Wire) and i2c1 (Wire1)" is the core default and is **overridden** by these variants; 20/21 would be illegal on `Wire` (I2C1). Sensors remain optional and default off. GPIO 6/7 stay data contacts only.

Other legal free pairs (8/9, 12/13, etc.) remain available on the Plus extra pads and on a Pico, but they are not selected. On a Pico, the official pinout's *default* I2C0 labels sit on **GP4 / GP5**; those boards are superseded anyway.

On a Pico, the official pinout's *default* I2C0 labels sit on **GP4 / GP5** (physical pins 6 and 7). Those are data contacts in this design, so a Pico swap must not use that default pair for the sensors.

---

## 3. Consolidated pin and power constraint table (from the repo)

No new limits are invented here. Open items stay open.

### 3.1 GPIO assignments

| GPIO | XIAO pad (standard) | Current assignment | Source |
| :---- | :---- | :---- | :---- |
| 0 | D6 | DRV8871 IN1 (`PIN_EPM_IN1`) | `firmware/pulse_driver.cpp` |
| 1 | D7 | DRV8871 IN2 (`PIN_EPM_IN2`) | same |
| 2 | D8 | Data pogo, contact index 0 | `PIN_CONTACT[6]`; PHASE0 |
| 3 | D10 | Data pogo, contact index 1 | same |
| 4 | D9 | Data pogo, contact index 2 | same |
| 5 | **not pinned out** on the standard XIAO; **D19 on the Plus** | Data pogo, contact index 3, on D19 of the locked Plus. `PIN_CONTACT` unchanged. 6→5 face change on hold | firmware + wiki pin map |
| 6 | D4 | Data pogo, contact index 4 only. Default `Wire` SDA / `FACE_SDA` is no longer used by firmware | firmware, netlist (historical name) |
| 7 | D5 | Data pogo, contact index 5 only. Default `Wire` SCL / `FACE_SCL` is no longer used by firmware | firmware, netlist (historical name) |
| 13 | **D20** (Plus) | Rev C `PIN_FUSE_STATUS`, input-only (compiled only with `-DDITTOBOT_REV_C_POWER`, default off). Not used in the power-out policy. Polarity and external circuit TBD; no on-board pull | firmware; [wiki pin map](https://wiki.seeedstudio.com/XIAO-RP2040/#pin-map); official [Plus schematic PDF](https://files.seeedstudio.com/wiki/XIAO-RP2040/res/XIAO_RP2040-Plus_SCH.pdf) and [V1.0 SCH&PCB zip](https://files.seeedstudio.com/wiki/XIAO-RP2040/res/XIAO_RP2040-Plus_V1.0_SCH&PCB.zip) (202004621): net GPIO13/D20 goes only to the RP2040 pin and add-on header pad U4.16 |
| 20 | **D14** (Plus) | I2C0 SDA (`PIN_I2C_SDA`), `Wire1` | firmware; wiki; arduino-pico Plus `pins_arduino.h` |
| 21 | **D13** (Plus) | I2C0 SCL (`PIN_I2C_SCL`), `Wire1` | firmware; wiki; same |
| 24 | **BAT_EN** (Plus) | `PIN_BAT_EN`, define only; firmware does not drive it | firmware; wiki / product page |
| 26 | D0 / A0 | NTC (`PIN_NTC = A0`) | firmware |
| 27 | D1 / A1 | Rev C `PWR_IN_SENSE` (ADC, compiled only with `-DDITTOBOT_REV_C_POWER`, default off) | firmware |
| 28 | D2 / A2 | Rev C `PWR_OUT_EN` (load-switch enable, same flag) | firmware |
| 29 | D3 / A3 | Plus **battery-voltage ADC only** (`PIN_BAT_SENSE`). Not a spare. Not a fuse-status or power-out sense line | firmware, wiki / product page |
| — | — | Optional TMP117 (0x48) and INA219 (0x40) on `Wire1` / `I2C_BUS` (GPIO 20/21), both default off | firmware |

### 3.2 Power and protection

| Item | Value / status | Source |
| :---- | :---- | :---- |
| Face bus | **12 V**, **≤ 1.25 A** continuous per joint (T4 gate) | PHASE0 / PHASE1 / LOCKS reference note; addendum v3 |
| Fast primary current limit | **1.5 A** eFuse / A's load switch trip; response ≤ 1 ms (TBD by part); F-OC | PHASE1 §4.2, §4.5. Distinct from the polyfuse. **RESOLVED** 2026-11-28 (Decided by Craig Ralls): 1.5 A stays the fast primary. See DISCREPANCIES §4 |
| Slow backup | **2 A** auto-reset polyfuse per face, upstream of the switch, headroom above 1.25 A (was 3.0 A; decided 2026-11-28 by Craig Ralls to match the 0914 pin's 2 A continuous rating) | PHASE1 §4.2 Backup row; addendum v3; DISCREPANCIES §5 |
| Polyfuse vs pin rating | **DECIDED:** polyfuse matched to **2 A** (was 3.0 A). Equals the 0914 catalog **2 A continuous** rating (pin 3 A peak). Hold vs trip current is undefined (no PN); a part marked 2 A may trip well above 2 A if 2 A is a hold rating. Locked 1.25 A unchanged. Margin: 1.25 A continuous < 1.5 A eFuse < 2 A polyfuse ≤ 2 A pin | DISCREPANCIES §5; BOM / Mill-Max citations |
| Sense divider | **TBD.** `DITTOBOT_PWR_SENSE_DIV_RATIO` is required at build; the repo specifies no ratio or parts. Must keep a 12 V bus below the 3.3 V ADC full scale | firmware Rev C block |
| Load switch | **TBD.** `PWR_OUT_EN` is written to an assumed load switch; no PN in the repo | firmware; PHASE1 "parts still to be chosen" |
| Pulse bank | **36–48 V**, **never on any face contact**. Coil pulse is from the local bank, not the face bus. Bank recharge ≤ 0.25 A, counted inside 1.25 A. | firmware; PHASE0 |

[CONTINUED IN NEXT PART]

---

## 7. Physical kill switch net (safety-hardening spec)

Status: **NET SPEC** (2026-11-29, Decided by Craig Ralls). Hardware interlock from docs/dittobot/specs/safety-hardening.md §6. This section documents the board-level net only; no part numbers are selected and no locked Phase 0 number changes.

### 7.1 Role

A normally-closed (NC), break-to-open switch wired in series on the pulse-bank feed to the DRV8871 VM pin. Pressing it opens the rail and the bank goes dead regardless of MCU state, firmware state, app state, profile, or serial command. It is the last line of defense: it assumes the MCU, the firmware watchdog, the dual-channel interrupt, and every software safety layer are all lying or dead. No software path can restore it.

### 7.2 Placement

- Mounted on the exterior of the 25 mm cell or on the carrier, reachable without opening the assembly, labeled and colored for identification by touch in low light.
- Electrically in series with the 36–48 V pulse-bank feed upstream of DRV8871 VM, so that even a stuck-high GPIO cannot energize the coil.
- Silkscreen: **KILL** (or E-STOP) with the standard emergency-stop symbol.
- Optional bleed resistor across the switch contacts to discharge residual bank voltage after open (value TBD with the first layout pass).
- Sits outside the 12 V face bus, outside the data pogos, and outside GPIO 0–29. It is a power-rail component, not a logic signal.

### 7.3 Requirements

- Rated for the pulse-bank voltage (36–48 V) with margin; a 60 V part is the floor.
- Simple SPST break action; debounce is unnecessary because the action is fail-safe in either direction.
- Survives the same environmental range as the board (−20 to 70 °C).
- Current rating sized to pulse-bank recharge ≤ 0.25 A continuous plus pulse peaks.

### 7.4 What it does not do

- It does not replace the 35 N interrupt, the soft safety skin, or the thermal governor. Those handle normal operation; the kill switch handles the case where normal operation has already failed.
- It does not disconnect the 12 V face bus. Face-bus isolation remains the load-switch / eFuse / polyfuse path in §3.2.
- Tripping KILL does not affect the 12 V face bus or logic rails; modules stay docked and communicating, only the coil drive is cut.

### 7.5 Test gates

- **T-KILL-1:** With the pulse bank charged and the DRV8871 commanded on via serial, opening KILL must drop VM to zero within one switching cycle and hold zero with no firmware action.
- **T-KILL-2:** After KILL is opened and restored, the pulse bank must not re-energize until an explicit operator re-arm (power cycle or serial `r` after manual restore). Firmware `r` clears software error flags only; it does not re-energize the bank through this net.

### 7.6 Open items

- Switch PN: TBD.
- Exact series location (VM feed vs coil side): TBD, to be decided with the first Rev C layout pass.
- Whether a second, redundant kill switch is added on the opposite face: TBD.
- Bleed-resistor value: TBD.

Paper until a part is chosen and a net is routed. Credit follows the measurement.
