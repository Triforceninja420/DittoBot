# Board revision spec — GPIO 5, I2C clash, pin and power constraints

Status: **PROPOSED**. Nothing in this file is selected, and nothing here changes a locked Phase 0 number, firmware behaviour, or face geometry.  
Author: Craig Ralls  
Date: **2026-11-28**  
Parent: Phase 0 face rev **2026-11-23b**; GPIO facts already recorded in [`HARDWARE_MAPPING.md` §7](HARDWARE_MAPPING.md#7-open-hardware-issues-xiao-rp2040-gpio).

The current logic board is the Seeed Studio XIAO RP2040 (`firmware/pulse_driver.cpp`, `bom/bom_netlist.txt`, [`BILL_OF_MATERIALS.md`](dittobot/BILL_OF_MATERIALS.md)). Two firmware-versus-board facts, already documented in HARDWARE_MAPPING §7 and not fixed there, are the reason this file exists:

1. GPIO 5 is a data-contact pin in firmware, but is not brought out on the standard XIAO RP2040.
2. GPIO 6 and 7 are both data-contact pins and the board's default I2C `Wire` pins. GPIO 29 is the only spare pad, and with Rev C power compiled in it is already reserved.

This file compares options, lists verified pin numbers with official URLs, consolidates the pin and power constraints already in the repo, and records a candidate-board checklist for Craig. **No board is selected.**

---

## 1. GPIO 5 is not pinned out on the standard XIAO RP2040

`firmware/pulse_driver.cpp` declares `PIN_CONTACT[6] = {2, 3, 4, 5, 6, 7}` for the six data pogos, so contact index 3 (the fourth data contact) is **GPIO 5**. Presence detection is active-low. The hard-lock mask is `0x3F` (all six bits). That is presence detection, not a power path ([`PHASE0.md`](PHASE0.md), Six data pogo contacts).

### 1.1 Verified pinouts

**Seeed Studio XIAO RP2040** (the current board), official wiki, [Getting Started with Seeed Studio XIAO RP2040 Series](https://wiki.seeedstudio.com/XIAO-RP2040/) (curl 200, 2026-11-28). The standard board uses the common 14-pin XIAO footprint, **11 GPIO pins** and three power pins, form factor **21 × 17.8 mm**. The wiki pin map (column "XIAO RP2040") is:

| XIAO pad | Function label (wiki) | RP2040 GPIO | Notes |
| :---- | :---- | :---- | :---- |
| D0 / A0 | GPIO26 | **26** | ADC0. Firmware NTC (`PIN_NTC = A0`) |
| D1 / A1 | GPIO27 | **27** | ADC1. Rev C `PWR_IN_SENSE` (when compiled in) |
| D2 / A2 | GPIO28 | **28** | ADC2. Rev C `PWR_OUT_EN` (when compiled in) |
| D3 / A3 | GPIO29 | **29** | ADC3. Rev C spare / reserved |
| D4 | SDA0, GPIO6 | **6** | Data contact index 4; default I2C data on this board |
| D5 | SCL0, GPIO7 | **7** | Data contact index 5; default I2C clock on this board |
| D6 | TX, GPIO0 | **0** | DRV8871 IN1 |
| D7 | RX, GPIO1 | **1** | DRV8871 IN2 |
| D8 | SCK, GPIO2 | **2** | Data contact index 0 |
| D9 | MISO, GPIO4 | **4** | Data contact index 2 |
| D10 | MOSI, GPIO3 | **3** | Data contact index 1 |
| D11 | — | — | Wiki: "Not available as an external pin" |

There is **no GPIO 5 pad** on the standard XIAO RP2040. The exposed GPIOs are **0, 1, 2, 3, 4, 6, 7, 26, 27, 28, 29**. That matches the Earle Philhower `pins_arduino.h` list already cited in HARDWARE_MAPPING §7 (D0–D10 map to 26, 27, 28, 29, 6, 7, 0, 1, 2, 4, 3 — no 5).

The same wiki table has a Plus column: **D19 = GPIO5** is listed as "Plus-only expansion GPIO". The standard board does not have D19. See §4 for the Plus as a same-footprint candidate, not a selection.

Wiki I2C naming vs the RP2040: the wiki labels D4/D5 "SDA0 / SCL0" and "I2C0". The RP2040 function-select table assigns **I2C1 SDA / I2C1 SCL** to GPIO 6 / 7 (see §2.2). That is a documentation name clash, not a second pin map. The hardware mux is I2C1. Flagged, not guessed.

**Raspberry Pi Pico**, official [Pico Datasheet](https://datasheets.raspberrypi.com/pico/pico-datasheet.pdf) (curl 200, 2026-11-28; Release 22, build date 19/11/2026) and official [Pico Rev3 pinout](https://datasheets.raspberrypi.com/pico/Pico-R3-A4-Pinout.pdf) (curl 200). Mechanical specification: a **51 × 21 mm**, 1 mm thick, 40-pin DIP-style PCB exposing **26** multi-function 3.3 V GPIO. §2.1 lists the GPIOs used for internal board functions as **GPIO 29** (ADC3, VSYS/3), **GPIO 25** (user LED), **GPIO 24** (VBUS sense), and **GPIO 23** (SMPS power-save). The remaining user GPIOs on the 40-pin edge are therefore **GPIO 0–22 and 26–28**, which **includes GPIO 5**. The official pinout diagram labels **GP5 on physical pin 7** (left edge, USB at the top; pin 1 = GP0, pin 6 = GP4, pin 7 = GP5, pin 9 = GP6, pin 10 = GP7).

**Raspberry Pi Pico W**, official [Pico W Datasheet](https://datasheets.raspberrypi.com/picow/pico-w-datasheet.pdf) (curl 200; Release 8, build date 19/11/2026) and official [Pico W pinout](https://datasheets.raspberrypi.com/picow/PicoW-A4-Pinout.pdf) (curl 200). Mechanical specification: **51 mm × 21 mm × 1 mm**. §2.1 internal functions: **GPIO 29** (wireless SPI CLK / ADC3 VSYS/3), **GPIO 25** (wireless SPI CS), **GPIO 24** (wireless SPI data/IRQ), **GPIO 23** (wireless power-on). User GPIOs on the 40-pin edge are again **GPIO 0–22 and 26–28**, which **includes GPIO 5**. The official Pico W pinout diagram also labels **GP5 on physical pin 7**.

RP2040 I/O on all of these boards is **3.3 V**. The 12 V / 1.25 A face bus must not be wired to a GPIO (firmware Rev C comment; [`PHASE0.md`](PHASE0.md)).

### 1.2 Option A — swap the board (keep six data lines)

Keep the committed six data pogos and the firmware contact list on GPIO 2–7, and use a board that actually brings **GPIO 5** out. Candidates (none selected):

- **Raspberry Pi Pico**, or **Raspberry Pi Pico W**. GPIO 5 is on physical pin 7, as verified above. Plenty of leftover pins for a free I2C pair (see §2.3).
- **A custom RP2040 carrier**, designed to the cell envelope, that pins out GPIO 5 and a free I2C pair. No design, SKU, or price exists in the repo.
- **Seeed Studio XIAO RP2040 Plus**, listed here because the official XIAO wiki pin map already shows **D19 = GPIO 5** as a Plus-only pad, on the same **21 × 17.8 mm** 14-pin XIAO footprint plus extra pads. It was not in the original "Pico / Pico W / custom carrier" shortlist; it is a same-family board that addresses the missing pin without leaving the XIAO outline. Not selected.

**Tradeoffs** (facts; no recommendation):

| Topic | Standard XIAO RP2040 (current) | Pico / Pico W | XIAO RP2040 Plus | Custom RP2040 carrier |
| :---- | :---- | :---- | :---- | :---- |
| Footprint vs 20 × 20 mm face and 25 mm cell | **21 × 17.8 mm** (wiki). 1 mm longer than the 20 mm face in one axis; both axes are under a 25 mm cell outline. Connector / keep-out / stack height are **TBD** (no mechanical stack-up in this file). | **51 × 21 mm** (Pico and Pico W datasheets). The 51 mm axis is larger than the 20 mm face and larger than the 25 mm cell body. A stock Pico or Pico W **does not fit inside a 25 mm cube**. It would have to sit outside the cell, or this option is not mechanically viable without a different module envelope (Craig's decision). | Same **21 × 17.8 mm** outline as the current board, plus extra back/side pads (wiki and Plus product page). Same face/cell fit questions as the standard XIAO, not the Pico's 51 mm problem. | Can be sized to the cell. No drawing exists. |
| Pins | GPIO 5 **not** pinned out. 11 GPIO total. | GPIO 5 on pin 7. 26 user GPIO (0–22, 26–28). Pico: GPIO 23/24/25/29 are on-board. Pico W: those four plus the wireless chip; the LED is on WL_GPIO0, not GPIO 25. | GPIO 5 on **D19** (wiki). 26 digital I/O per the wiki (11 common + 15 extra pads), including a second I2C on GPIO 20/21 (D14/D13). | Designer chooses. Must include GPIO 5 if six data lines stay on 2–7. |
| Power path | Wiki: on-board DC-DC, 5 V (Type-C / VIN / 5V pin) to 3.3 V; I/O is 3.3 V. Repo already has a 3.3 V buck/LDO for the XIAO; do not put coil voltage on VCC. | On-board buck-boost from VSYS **~1.8–5.5 V** to 3.3 V; GPIO fixed at 3.3 V; 3V3 recommended load less than 300 mA (Pico datasheet §2.1). This is a different power path from the repo's "LDO for XIAO" line. A swap would need a power-path review. Not designed here. | Wiki: onboard PMIC, BAT+/BAT−/BAT_EN, Type-C 5 V. Still 3.3 V I/O. Power-path differences vs the standard XIAO are not designed here. | Designer chooses. 12 V bus still must not land on a GPIO. 36–48 V pulse bank never on a face contact. |
| Cost (as shown on the cited pages, 2026-11-28; see §4) | Seeed store: **USD $3.90** (China/Germany warehouse), **USD $4.99** (United States warehouse). Repo BOM range is $5–7, which is an in-repo approximation, not this page. | Adafruit Pico **USD $4.00**. Adafruit Pico W **USD $6.00** (that page listed OutOfStock). SparkFun Pico **USD $4.60**. Official raspberrypi.com product pages returned curl 403 (bot-blocked, not treated as dead). | Seeed store: **USD $4.90** (China/Germany warehouse), **USD $5.99** (United States warehouse). | TBD; no SKU. |
| Firmware / protocol | Six-line contact list cannot be wired as-is (GPIO 5 missing). No firmware change is made here. | GPIO 2–7 all exist, so the six-line list and `0x3F` mask can stay. A board-variant pin map may still be needed (A0/A1… vs GP numbers; Pico W onboard functions). Not written here. | GPIO 2, 3, 4, 6, 7 stay on the common XIAO pads; GPIO 5 is on the extra D19 pad, so the six-line list can be wired if D19 is used. Firmware is not changed here. | Same, if GPIO 5 is brought out. |
| Six data pogos | Unchanged (but one contact is unwired). | Unchanged. | Unchanged, if D19 is wired. | Unchanged, if GPIO 5 is wired. |

Option A does **not** touch the committed six-data-pogo face or the 18 paper locks, provided the new board actually pins out GPIO 5 and the firmware contact list stays `{2, 3, 4, 5, 6, 7}`.

### 1.3 Option B — reroute the protocol to five data lines

Keep the standard XIAO RP2040, drop GPIO 5, and run the face on the five pads that do exist (GPIO 2, 3, 4, 6, 7).

That is not a board-only change:

- Firmware: `PIN_CONTACT[6]` and the hard-lock mask `0x3F` (all six bits) would have to become a five-contact list and a five-bit mask. That is a firmware-behaviour change. **Not done here.**
- Face geometry: [`PHASE0.md`](PHASE0.md) and the Phase 0 CAD (`cad/voxel_cell_phase0_20mm.scad`) specify **six** data contacts on a hex ring, r = 6.25 mm, at 50/110/170/230/290/350°. Dropping a pogo would change that ring. **Not done here.**
- Lock / commitment flag: "six data pogo contacts" is a committed Phase 0 face fact. It is **not** one of the 18 numbered paper locks in [`LOCKS.md`](LOCKS.md) by itself (the numbered locks are the test bars, the two-stacks rule, drive discipline, and the companion gates, including the committed 20 mm face). Reducing the data-pogo count would still change committed Phase 0 contact geometry and the firmware contact protocol. **That needs Craig's decision before any such change.** This file does not take Option B.

Tradeoff in brief: Option B avoids a board swap and keeps the 21 × 17.8 mm outline, at the cost of a face-geometry and firmware change that this pass will not make.

---

## 2. GPIO 6/7 I2C clash; GPIO 29 is the only spare on the current board

Optional sensors in `firmware/pulse_driver.cpp`:

- **TMP117**, I2C address 0x48, `USE_TMP117` default **`false`**.
- **INA219**, I2C address 0x40, `USE_INA219` default **`false`**.

Both use `Wire`. On the current board, default `Wire` is SDA = GPIO 6, SCL = GPIO 7 (`pins_arduino.h`; `bom/bom_netlist.txt` nets `FACE_SDA` / `FACE_SCL`). Those pins are also data contact indices 4 and 5.

The sensors are **optional and default off**, so the clash only matters if they are fitted. The NTC on A0 (GPIO 26) is the default thermal path when the TMP117 is off. This file does not enable the sensors and does not reassign GPIO 6 or 7.

### 2.1 What is free on the current board

HARDWARE_MAPPING §7 already walked the pads this board exposes (0–4, 6, 7, 26–29):

- With Rev C off, the only legal I2C pair that avoids the data contacts, the DRV8871 (GPIO 0/1), and the NTC is **GPIO 28 (SDA) + GPIO 29 (SCL)** on I2C0.
- With Rev C on, GPIO 28 is `PWR_OUT_EN` and GPIO 29 is the reserved spare, so **there is no free legal I2C pair on this board**.

GPIO 29 is not a drop-in substitute for GPIO 5 (already reserved under the Rev C flag, and it is not GPIO 5).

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

No pair is selected. A natural example, only as an illustration, is **I2C0 on GPIO 8 (SDA) + GPIO 9 (SCL)**: both are user pins on the Pico and Pico W (official pinouts: GP8 / GP9 are physical pins 11 and 12), and both appear as Plus-only pads on the XIAO RP2040 Plus wiki map (D27 = GPIO 8, D26 = GPIO 9). The Plus wiki also already names a second I2C on **GPIO 20 (SDA1) + GPIO 21 (SCL1)** (D14/D13), which is I2C0 in the RP2040 table. Either would work if the pads are actually wired. Firmware is not remapped here.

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
| 5 | **not pinned out** | Data pogo, contact index 3, **unwired** on this board | firmware + wiki pin map |
| 6 | D4 | Data pogo, contact index 4; also default `Wire` SDA / `FACE_SDA` | firmware, netlist |
| 7 | D5 | Data pogo, contact index 5; also default `Wire` SCL / `FACE_SCL` | firmware, netlist |
| 26 | D0 / A0 | NTC (`PIN_NTC = A0`) | firmware |
| 27 | D1 / A1 | Rev C `PWR_IN_SENSE` (ADC, compiled only with `-DDITTOBOT_REV_C_POWER`, default off) | firmware |
| 28 | D2 / A2 | Rev C `PWR_OUT_EN` (load-switch enable, same flag) | firmware |
| 29 | D3 / A3 | Spare / reserved (e.g. power-out sense, fuse-status). Only free pad on this board | firmware, HARDWARE_MAPPING §7 |
| — | — | Optional TMP117 (0x48) and INA219 (0x40) on `Wire`, both default off | firmware |

### 3.2 Power and protection

| Item | Value / status | Source |
| :---- | :---- | :---- |
| Face bus | **12 V**, **≤ 1.25 A** continuous per joint (T4 gate) | PHASE0 / PHASE1 / LOCKS reference note; addendum v3 |
| Fast primary current limit | **1.5 A** eFuse / A's load switch trip; response ≤ 1 ms (TBD by part); F-OC | PHASE1 §4.2, §4.5. Distinct from the polyfuse. DISCREPANCIES §4 is still open on whether this trip should be retuned |
| Slow backup | **3.0 A** auto-reset polyfuse per face, upstream of the switch, headroom above 1.25 A | PHASE1 §4.2 Backup row; addendum v3 |
| 3.0 A polyfuse vs pin rating | **OPEN.** Comparable Mill-Max 0914 catalog rating is **2 A continuous / 3 A peak**. The 3.0 A backup can pass more than that continuous figure. Options stay in DISCREPANCIES §4. Locked 1.25 A is unchanged | DISCREPANCIES §4; BOM / Mill-Max citations |
| Sense divider | **TBD.** `DITTOBOT_PWR_SENSE_DIV_RATIO` is required at build; the repo specifies no ratio or parts. Must keep a 12 V bus below the 3.3 V ADC full scale | firmware Rev C block |
| Load switch | **TBD.** `PWR_OUT_EN` is written to an assumed load switch; no PN in the repo | firmware; PHASE1 "parts still to be chosen" |
| Pulse bank | **36–48 V**, **never on any face contact**. Coil pulse is from the local bank, not the face bus. Bank recharge ≤ 0.25 A, counted inside 1.25 A | PHASE1 §4.2; LOCKS drive discipline; POWER_ARCHITECTURE; firmware hard rule |
| Logic | 3.3 V only. Do not put coil or 12 V bus voltage on the MCU VCC or a GPIO | BOM, PHASE0, firmware |

---

## 4. Ordering — candidate boards (nothing selected)

Prices are quoted **only as shown on the page** on **2026-11-28** (America/Los_Angeles). Currency is the page's currency. A 403 is treated as bot-blocking, not as a dead link. Official Raspberry Pi product pages are listed for reference with that 403; working reseller pages (curl 200) carry the prices.

| Candidate | Role | Official / product URL (curl) | Price as shown | Footprint / GPIO 5 |
| :---- | :---- | :---- | :---- | :---- |
| Seeed Studio XIAO RP2040 | Current board, not a revision pick | [Seeed store](https://www.seeedstudio.com/XIAO-RP2040-v1-0-p-5026.html) (200); [wiki pin map](https://wiki.seeedstudio.com/XIAO-RP2040/) (200) | USD **$3.90** (China / Germany warehouse), USD **$4.99** (United States warehouse). Visible price on the page: USD $3.90. Repo BOM approximates $5–7 | 21 × 17.8 mm. GPIO 5 **not** pinned out |
| Seeed Studio XIAO RP2040 Plus | Same-family Option A candidate (not in the original Pico/Pico W/custom shortlist) | [Seeed store](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html) (200); same wiki pin map, Plus column (200) | USD **$4.90** (China / Germany warehouse), USD **$5.99** (United States warehouse). Visible price on the page: USD $4.90. SKU 100059977 | 21 × 17.8 mm. GPIO 5 on **D19** (wiki) |
| Raspberry Pi Pico | Option A candidate | [Pico datasheet](https://datasheets.raspberrypi.com/pico/pico-datasheet.pdf) (200); [Pico Rev3 pinout](https://datasheets.raspberrypi.com/pico/Pico-R3-A4-Pinout.pdf) (200); [Adafruit 4864](https://www.adafruit.com/product/4864) (200); [SparkFun](https://www.sparkfun.com/raspberry-pi-pico.html) (200). Official product page [raspberrypi.com/products/raspberry-pi-pico](https://www.raspberrypi.com/products/raspberry-pi-pico/) returned **403** (bot-blocked, not treated as dead) | Adafruit: USD **$4.00**. SparkFun: USD **$4.60** | 51 × 21 mm. GPIO 5 on **physical pin 7** |
| Raspberry Pi Pico W | Option A candidate (wireless; GPIO 23–25 and 29 are on-board / radio) | [Pico W datasheet](https://datasheets.raspberrypi.com/picow/pico-w-datasheet.pdf) (200); [Pico W pinout](https://datasheets.raspberrypi.com/picow/PicoW-A4-Pinout.pdf) (200); [Adafruit 5526](https://www.adafruit.com/product/5526) (200). Official product page [raspberrypi.com/products/raspberry-pi-pico-w](https://www.raspberrypi.com/products/raspberry-pi-pico-w/) returned **403** (bot-blocked, not treated as dead) | Adafruit: USD **$6.00**. That Adafruit page listed **OutOfStock** on the check date | 51 × 21 mm. GPIO 5 on **physical pin 7** |
| Custom RP2040 carrier | Option A candidate | No SKU. RP2040 mux: [RP2040 datasheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf) §2.19.2 (200) | TBD | Designer-defined. Must pin out GPIO 5 if six data lines are kept, plus a free I2C pair from §2.3 |

### 4.1 Decision checklist (Craig)

Nothing below is pre-ticked.

1. **Keep six data pogos, or reduce to five?** Reducing the count changes committed Phase 0 contact geometry and firmware (`PIN_CONTACT`, `0x3F` mask). That needs an explicit decision. This file does not take Option B.
2. If six lines stay: **which board pins out GPIO 5** — Pico, Pico W, XIAO RP2040 Plus, a custom carrier, or stay on the standard XIAO and leave contact index 3 unwired (status quo, not a fix)?
3. Does a **stock Pico / Pico W (51 × 21 mm) fit the mechanical plan at all**, given the 20 mm face and the 25 mm cell body? If not, drop those as in-cell boards and consider Plus or a custom carrier.
4. **Which I2C pair** is reserved on the revised board (a free pair from §2.3), and are TMP117 / INA219 still optional?
5. **Power-path review** if the board is not a standard XIAO: Pico/Pico W SMPS (VSYS 1.8–5.5 V, 3V3 < 300 mA guidance) vs the repo's 3.3 V LDO-for-XIAO line vs the Plus PMIC. 12 V must still not land on a GPIO. Pulse bank 36–48 V still never on a face contact.
6. Confirm cost against the prices in the table (pages and warehouses move; requote on the order date).
7. Pre-existing opens, unchanged by this file: sense **divider ratio TBD**, **load switch TBD**, **3.0 A polyfuse vs 2 A pin continuous** (DISCREPANCIES §4), and the 1.5 A eFuse trip vs 3.0 A polyfuse retune question (also §4).

---

## 5. Ambiguities and items left open

- Seeed wiki labels D4/D5 "I2C0"; the RP2040 F3 mux on GPIO 6/7 is **I2C1**. Quoted as a name clash.
- No mechanical stack-up exists for USB-C / header / keep-out of a 21 × 17.8 mm XIAO (or Plus) inside the 25 mm cell, or behind a 20 mm face.
- Pico / Pico W in-cell fit is not a close call: 51 mm exceeds 25 mm. How (or whether) a Pico would be used off-cell is undecided.
- Default Pico I2C0 pins (GP4/GP5) collide with data lines; a Pico swap must pick a different pair. Not assigned.
- XIAO RP2040 Plus GPIO 5 is on an extra pad (D19), not on the common 14-pin header. A carrier or wiring plan that only uses the 14 common pins would still miss GPIO 5. Flagged.
- Divider ratio, load switch PN, polyfuse vs pin continuous rating, and the 1.5 A / 3.0 A coordination question remain open in their existing places.
- Official raspberrypi.com product pages 403'd from this environment; prices are taken from curl-200 reseller pages only.
- This file does not contact vendors, place an order, or change firmware, locks, or CAD.
