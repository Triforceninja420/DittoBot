# Discrepancies

Resolved items record an author decision.

## 1. CAD vs dimension table (Phase 0 20 mm face) — RESOLVED (2026-11-28, Craig)

CAD (`cad/voxel_cell_phase0_20mm.scad`) is the source of truth for chamfer, side ridges, and capture lateral. The old dimension-table / `docs/PHASE0.md` values are retired.

| Item | Authoritative (CAD) | Retired (old table / PHASE0) |
| :--- | :--- | :--- |
| Chamfer | 1.00 mm (`chamfer = 1.00`) | 0.50 mm |
| Side ridges | 1.00 mm high × 1.00 mm wide (`ridge_h = 1.00`, `ridge_w = 1.00`) | 0.50 high × 0.60 wide |
| Capture lateral | ±2.00 mm (SCAD header; no SCAD variable) | ±2.50 mm |

The dimension table, `docs/PHASE0.md` (Geometry, Capture), the faceplate SVG labels, and the `docs/PUBLIC_ARTICLE.md` Capture row were updated to the CAD values. Contact ring and latch-pin positions were already reconciled in commit `bcb8117`.

`sims/phase0_monte_carlo.py` already uses ridge 1.0 × 1.0 and chamfer 1.0 (comment: "CAD ridge widened 0.60→1.0 mm wide, 0.50→1.0 mm high; chamfer 0.50→1.0 mm"). That sim was not edited.

## 2. Pulse bank range — RESOLVED (2026-11-28, Craig)

The pulse bank range is **36–48 V** everywhere. `docs/PHASE1.md` §4.2 was updated from "Pulse bank (30–48 V)" to "Pulse bank (36–48 V) | Never on any face contact". That matches `DESIGN.md`, `BUILD.md`, `BASELINE_UPGRADES.md`, `MIN_PARTS.md`, `MEASUREMENT_CARD.md`, `POWER_ARCHITECTURE.md`, and the `LOCKS.md` 36 V nominal (stay under 45 V abs) wording. The old PHASE1 30–48 V figure is retired.

## 3. Release-retention vs power-pin spring force — DECIDED (2026-11-28, Decided by Craig Ralls); part number still OPEN

**Decision:** keep the locked **≥ 1.8 N** retention bar. The route is **lower-force power-pin springs**, not raising the bar. Raising the bar was considered and **not chosen** (kept as a historical note in [`BENCH_TARGET_SPEC.md`](BENCH_TARGET_SPEC.md) §1).

The four proposed power pins' catalog mid-stroke force on the comparable 0914 / spring #77 is about 2.35 N (4 × 60 gf). That figure **exceeds** 1.8 N as a simple opposing sum. Direction: a compressed pogo spring pushes the faces apart. A simple model is `net hold = available axial hold − pogo push-apart`. 1.8 N is the required net, not a measured available hold. Available hold at working stroke, seating-spring direction, and working stroke vs mid stroke remain undefined (see the bench spec). Those facts are unchanged by the decision.

**Still OPEN: which part.** No power-pin PN is selected. A published in-band example is Mill-Max spring #72 on `0906-1-15-20-72-14-11-0` (different body from the 0914 comparable; no `0914-…-72` exists).

**PRE-ORDER GATE.** Mill-Max #72 mid-stroke force is contradicted in the published sources: **35 gf** in the 2021 catalog (`023M-028M`) vs **45 gf** in the low-force announcement (0933/0992). That conflict **must be confirmed directly with Mill-Max in writing** before any part is selected or ordered. No part may be selected on a contradicted value. This file does not contact the vendor. Full citations stay in the bench spec and the BOM.

**UNVERIFIED (t282u).** The locked bars (≥ 1.8 N retention, insertion peak ≤ 5 N with ten contacts) are unchanged and are **not** marked verified. Meeting those bars on a face that includes the four proposed power pins requires a bench mating-force measurement per [`BENCH_TARGET_SPEC.md`](BENCH_TARGET_SPEC.md) §3, or an FEA / mating-force model. Catalog mid-stroke arithmetic and the decided lower-force route (PN still open) are not a substitute. No new force number is invented here.

## 4. PHASE1 1.5 A eFuse vs Rev C polyfuse — RESOLVED (2026-11-28, Decided by Craig Ralls)

These are two distinct protection elements, and both roles stay:

- **Fast primary:** the 1.5 A electronic cutoff — A's load switch / eFuse trip 1.5 A, response ≤ 1 ms (TBD by part), and F-OC ("A's eFuse trip > 1.5 A"). Unchanged.
- **Slow backup:** the auto-reset polyfuse per face, upstream of the switch, headroom above 1.25 A (per addendum v3). The backup **rating** is now **2 A** (was 3.0 A; decided 2026-11-28 by Craig Ralls to match the 0914 pin's 2 A continuous rating). See §5.

`docs/PHASE1.md` §4.2 states that split in one clarifying line. Addendum v3 is updated with a dated revision note; the v2 addendum is historical and was not edited.

`T4_CURRENT_MU` 1.5 A in HARDWARE_MAPPING / the Phase 0 Monte Carlo is a bus-capability distribution (gate ≥ 1.25 A), not a fuse. The shear safety factor ≥ 1.5 is a different quantity. Neither was changed.

Coordination with the decided values: **1.25 A continuous < 1.5 A eFuse < 2 A polyfuse ≤ 2 A pin** (0914 catalog continuous). Locked 1.25 A and the 1.5 A eFuse trip are unchanged.

## 5. Polyfuse vs comparable pin 2 A continuous rating — DECIDED (2026-11-28, Decided by Craig Ralls): match the polyfuse to 2 A (was 3.0 A)

**Decision:** set the per-face auto-reset polyfuse to **2 A** (was 3.0 A; decided 2026-11-28 by Craig Ralls to match the 0914 pin's 2 A continuous rating). The other options recorded when this item was open — a higher-rated pin, or splitting power across the Rev C in/out pairs — were **not chosen**. Locked **≤ 1.25 A** operating current and the **1.5 A** eFuse trip are unchanged. No polyfuse PN is selected.

The 3.0 A figure had exceeded the comparable Mill-Max 0914 pin's **2 A continuous** rating in the 2021 catalog (and equalled that pin's **3 A peak**). Digi-Key prints **2 A** for the same MPN (`0914-0-15-20-77-14-11-0`). Mill-Max's product page prints **7 A at 30 °C rise / 5.6 A derated**, which is not what Digi-Key prints and is not the catalog 2 A / 3 A peak pair. With the decided 2 A backup, the marked polyfuse rating equals the catalog continuous pin rating.

**Hold vs trip — flagged, still open at the part level.** The repo has no polyfuse PN and no hold/trip curve. A device marked "2 A" often uses 2 A as a *hold* current, with trip well above hold. If that is the case here, the part could pass more than 2 A before opening and would again exceed the pin's 2 A continuous catalog rating. This file does not invent a hold/trip ratio. A selected PN must come with a published hold and trip (or time-current) curve before the backup can be claimed to stay at or under the pin's 2 A continuous rating under a failed-eFuse overload.

Live references (PHASE1, PHASE0, TEST_RIG, BOM, addendum v3, BOARD_REVISION_SPEC, the proposed Rev C power-check constant `POLYFUSE_MA`) were updated to 2 A with the "was 3.0 A; decided 2026-11-28…" note. `docs/dittobot_power_addendum_v2.txt` is historical and was not edited. DRV8871 ILIM ~3.0 A is a different quantity and was not changed.

## 6. XIAO RP2040 GPIO 5 and GPIO 6/7 I2C clash — resolved by locked Plus platform and firmware remap (2026-11-28, Decided by Craig Ralls)

The standard XIAO RP2040 facts remain as recorded in [`HARDWARE_MAPPING.md` §7](HARDWARE_MAPPING.md#7-open-hardware-issues-xiao-rp2040-gpio): GPIO 5 is not pinned out, and GPIO 6/7 are both data contacts and the default `Wire` (I2C1) pins. **Platform locked:** Seeed Studio XIAO RP2040 Plus. GPIO 5 is exposed as **D19**, which resolves the unexposed-pin issue and keeps six data pogos on GPIO 2–7. The 6→5 data-line face change is **on hold**.

**Firmware remap (this pass):** optional TMP117 / INA219 I2C moves to **GPIO 20 (SDA) / 21 (SCL)** on RP2040 **I2C0**, using `Wire1.setSDA` / `setSCL` before `begin()` (`I2C_BUS` is `Wire1`). On the Seeed variants, `Wire` is I2C1 and `Wire1` is I2C0, so 20/21 is illegal on `Wire`. GPIO 6/7 remain data contacts only. Details and the compile result are in [`BOARD_REVISION_SPEC.md`](BOARD_REVISION_SPEC.md).

**GPIO 29 conflict — resolved in firmware:** GPIO 29 (A3) is the Plus **battery-voltage ADC only** (`PIN_BAT_SENSE`), enabled by **BAT_EN = GPIO 24** (define only; not driven). It is no longer a Rev C spare.

**Fuse-status pin:** assigned to **Plus D20 / GPIO 13** (`PIN_FUSE_STATUS`), input-only under the Rev C flag. Verified on the official Plus schematic (wiki pin map + SCH PDF / V1.0 SCH&PCB zip, 202004621: net goes only to the RP2040 pin and add-on header pad U4.16). No on-board pull; polarity and the external status circuit are TBD; not used in the power-out policy. Details in [`HARDWARE_MAPPING.md` §7](HARDWARE_MAPPING.md#7-open-hardware-issues-xiao-rp2040-gpio) and [`BOARD_REVISION_SPEC.md`](BOARD_REVISION_SPEC.md).

Sensors remain optional and default off. A **PROPOSED** per-module 12 V / cell path is in BOARD_REVISION_SPEC §6. T11 19/21% SoC follows the **module's own Li-ion cell** (recommended by assistant, per Craig's request to decide (t280u); Craig may override); a cell-voltage→SoC mapping is TBD. The 5 V pad is **USB 5 V power in/out (VBUS)**; earlier "charger input" language is superseded (2026-11-28).

## 7. 25 mm cell MCU is the Plus; 25 mm face nets on GPIO 6/7 remain flagged (2026-11-28, Decided by Craig Ralls)

Craig decided (t282u) that the 25 mm cell also uses the Seeed Studio **XIAO RP2040 Plus**, the same locked platform as Phase 0. Live 25 mm MCU names were retargeted. Where a price or PN was already listed, the line uses SKU **100059977** and the Seeed prices already recorded in [`BOARD_REVISION_SPEC.md`](BOARD_REVISION_SPEC.md): USD **$4.90** (CN/DE warehouse), USD **$5.99** (US warehouse), 2026-11-28. GPIO 5 = **D19**. I2C is GPIO **20 (SDA, D14) / 21 (SCL, D13)**, per the official [Seeed pin map](https://wiki.seeedstudio.com/XIAO-RP2040/#pin-map) (Plus column). A wording that writes "GPIO 20/21 = D13/D14" swaps those D-numbers relative to the wiki and is not followed.

**Flagged, not reassigned:** [`bom/bom_netlist.txt`](../bom/bom_netlist.txt) still routes `FACE_SDA` to U1:GPIO6 / J3 (DATA_A) and `FACE_SCL` to U1:GPIO7 / J4 (DATA_B). Optional TMP117 / INA219 I2C on the Plus is GPIO 20/21 via `Wire1`. Those 25 mm face nets were left on 6/7 because it is unclear whether J3/J4 are a face data pair that happened to use the old default `Wire` pins, or are meant to be the sensor I2C bus.

**Also flagged (now addressed in §8 / PHASE1 §4.1, t282u):** [`docs/dittobot/COMMUNICATION_PROTOCOL.md`](dittobot/COMMUNICATION_PROTOCOL.md) had cited the PHASE1 data-ring assignment (pogo 1/2 = +12 V, 3/4 = GND, 5 = sense, 6 = DATA). Phase 1 power was rerouted to the Rev C pins in that pass; remaining open electrical questions are in §8.

## 8. Rev C pair polarity, sense home, and data ground return — polarity DECIDED (2026-11-28, Decided by Craig Ralls); sense home and P1-T8 still OPEN

Phase 1 power crosses on the addendum v3 dedicated pins (A's OUT-A / OUT-B mating B's IN-A / IN-B). The six data-ring pogos are data only. The 1.5 A eFuse and 2 A polyfuse are unchanged.

**Pair polarity — DECIDED (2026-11-28, Decided by Craig Ralls, official, not a proposal):** on both the IN and OUT pairs, **A = +12 V** and **B = GND**. **OUT-A mates the partner's IN-A**; OUT-B mates the partner's IN-B. Geometry check (no commit would have been made if this had failed): the published v3 / CAD coordinates already satisfy OUT-A = -IN-A and OUT-B = -IN-B, so a 180 degree in-plane correspondence (v3 §4, A's out mates B's in) lands +12 V on +12 V and GND on GND, not A on B. A proper pancake-flip (reflection through an in-plane axis) does not align the asymmetric 3-pin latch pattern (73 / 155 / 328 deg); that pattern is a clocking key, and this polarity correspondence is the 180 degree rotational one already built into the coordinates.

**Data ground return — resolved with that decision:** pogo 6 remains DATA. Its signal reference is the Rev C GND pins (IN-B / OUT-B). On the Phase 1 two-module joint that is A's OUT-B mating B's IN-B.

Still open, and **not invented**:

- **Sense home.** The previous pogo-5 presence / Kelvin-sense role has no Rev C assignment in v3. It is not moved back onto a data-ring pogo.
- **P1-T8 single-contact redundancy.** The old test assumed a second +12 V (and GND) path on the data ring. v3 does not document that redundancy on the in/out pairs. A replacement test was not invented.

See [`PHASE1.md` §4.1](PHASE1.md#41-contacts).
