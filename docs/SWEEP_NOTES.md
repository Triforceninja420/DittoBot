# Sweep notes (2026-11-28)

A wording and consistency sweep after Rev C and the 2026-11-28 author decisions. This file records hits that were left unchanged, or clarified only, rather than rewritten. It does not retune locked numbers, and it does not guess.

## Pogo-count search

Searched the tree, case-insensitively, for `six pogo`, `6 pogo`, `six-pogo`, `6x pogo`, and `6-pogo` (and close forms such as `6× pogo` / `six pogos`).

### Clarified as the data ring only (not changed to ten)

These refer to the locked six-contact ring (r = 6.25 mm, angles 50/110/170/230/290/350), not the whole face. The word "data" was added where it helped:

- `cad/DittoBot_Phase0_FacePlate_Dimensions.txt` — `CONTACTS (6 data)`; "outside locked 6-pogo data ring"
- `cad/voxel_cell_phase0_20mm.scad` — "6x data pogo on ring"; "6-pogo data ring holes"
- `docs/PHASE0.md` — heading `### Contacts (6 data)` (the Approach line already says ten total)
- `docs/PHASE1.md` — "6 data contacts on hex ring"
- `docs/MEASUREMENT_CARD.md` — "6× data pogo/leaf on hex ring" (T8–T11 are already listed separately as proposed tests)
- `docs/dittobot/COMMUNICATION_PROTOCOL.md` — "six data pogo contacts" (handshake / soak live on that ring)
- `docs/dittobot_power_addendum_v3.txt` — "existing 6-pogo data ring" (the four power pins sit outside it)
- `docs/FIRST_ARTICLE.md` — "six data pogos on GPIO 2–7"
- `firmware/pulse_driver.cpp` — comment only: "six data pogos". The code still uses `PIN_CONTACT[6] = {2, 3, 4, 5, 6, 7}` and was not changed. The four proposed power pins are not in this firmware.
- `docs/PUBLIC_ARTICLE.md` — data-ring table row, "six data pogos on the 6.25 mm ring", firmware "six data contacts on GPIO 2–7", and first-coupon "six data pogos" (see flags below)
- `docs/dittobot/TEST_RIG.md` and `docs/dittobot/BILL_OF_MATERIALS.md` partner/fixture language — "six data contacts" (see flags below)
- `docs/dittobot/BILL_OF_MATERIALS.md` priced pogo row — "Six data contacts" on the locked ring (qty 6)

### Updated to the whole face (ten: six data + four proposed power)

- `docs/dittobot/BILL_OF_MATERIALS.md` — 25 mm contrast ("not the Phase 0 face (six data pogos plus four proposed power, per addendum v3)")
- `docs/dittobot/BILL_OF_MATERIALS.md` — Phase 0 article description, which names the whole face

### Left unchanged (historical)

- `docs/dittobot_power_addendum_v2.txt` — Rev B as restored at `0cc9f90`. Still has `6-pogo ring`, `Author: Craig Christ`, parent `2026-11-23-b`, 5 V / 2.0 A language, T6–T9, and `Max 10 modules per tap at 2.0 A`. Kept as a historical file.
- `retired/` — not edited. Older face/table wording there is historical.

### Flagged, not guessed

- **Partner / fixture "six contacts"** in `docs/dittobot/BILL_OF_MATERIALS.md` and `docs/dittobot/TEST_RIG.md`. Clarified as *data* contacts, which matches the locked Phase 0 tests (T1–T7). The repo does not say whether a Rev C partner or fixture must also present four power-pin receptacles.
- **Phase 0 BOM pogo row** still prices only the six data contacts. No priced line was added for the four proposed power pins (no in-repo PN or price).
- **`docs/PUBLIC_ARTICLE.md` Contacts table** still describes only the locked data ring (Mill-Max 0906, r = 6.25 mm, those six angles). The four proposed power pins were not added to that public table.
- **`docs/PUBLIC_ARTICLE.md` first coupon** ("six data pogos … taken through A1–A8 and gates 1–7"). This is the locked first-article path. Whether that coupon should also include the four proposed power pins is not decided.
- **`firmware/pulse_driver.cpp`** detects six data contacts on GPIO 2–7 only unless built with `-DDITTOBOT_REV_C_POWER` (JAD-19, default off). With the flag, it adds PROPOSED Rev C power-pin support: GPIO 27 (A1) `PWR_IN_SENSE` through an assumed divider, GPIO 28 (A2) `PWR_OUT_EN` to an assumed load switch, GPIO 29 (A3) spare. Still stubbed or assumed (no repo spec): the divider ratio (build must supply `DITTOBOT_PWR_SENSE_DIV_RATIO`), the load switch, the SoC source (serial `S<n>` stub; unknown SoC means power-out off), charger vs module (always "live, unknown"; Phase 1 ID exchange is a candidate), and a fuse-status line (none). The over-1.25 A cut needs `-DDITTOBOT_REV_C_INA219_ON_POWER_OUT` plus `USE_INA219 = true`, and assumes the INA219 shunt is in the power-out path. T11 at exactly 20% holds the previous state. Power-out is gated on the whole SoC rule even when power-in is present, which would also cut chain pass-through at low SoC; the addendum is unclear on whether that is intended.
- **Pre-existing firmware issues found, not fixed (outside Rev C scope):** (1) `pulse_driver.cpp` does not compile at tip: `PIN_CONTACT` initializer closes with `)`, `enum FaceState` closes with `)`, and `uvint8_t` / `uvint32_t` remain at three places even though the header comment says they were fixed (commit 7183b4d only added the comment). `docs/PUBLIC_ARTICLE.md` says it compiles; that is not true of this tree. (2) GPIO 5 (contact index 3) is not pinned out on the XIAO RP2040. (3) GPIO 6 and 7 (contacts 5 and 6) are also the board's default I2C `Wire` pins and `bom/bom_netlist.txt` `FACE_SDA` / `FACE_SCL`, so TMP117 / INA219 on `Wire` would share them. (4) `docs/FIRST_ARTICLE.md` §4 still says a 60 °C threshold; the firmware and PHASE0 use 41 °C.

## Consistency pass

Checked: 12 V face bus, 1.25 A, T8–T11 (proposed power tests), Craig Ralls (author lines), 2026-11-23b, max 8 modules at 1.25 A, chamfer 1.00, ridges 1.00 × 1.00, capture ±2.00, pulse bank 36–48 V.

- **Soft-dock 2.5 mm / 7°** is a locked test gate, not the Capture lateral feature (±2.00). It was not changed.
- **`docs/PUBLIC_ARTICLE.md` prose** "from up to 2.5 mm off-centre and 7° off-angle" is that soft-dock window, not the Capture lateral ±2.00 mm row (already 1.0 mm chamfer / 1.0 × 1.0 mm ridges / ±2.00). Left unchanged.
- **Rev B `v2`** still has max 10 modules at 2.0 A, 5 V, T6–T9, `Craig Christ`, and `2026-11-23-b`. Historical; left unchanged. Live Rev C `v3` has max 8 modules at 1.25 A, 12 V, T8–T11, `Craig Ralls`, and `2026-11-23b`.
- **Pulse bank 36–48 V** is consistent in the live docs. The only remaining "30–48 V" mention is the resolved note in `docs/DISCREPANCIES.md`.
- **`docs/PHASE1.md` still cites a `PHASE0.md` electrical section** (pogo 1/2 = +12 V, etc.) that `PHASE0.md` does not contain. Pre-existing; not invented here. `TEST_RIG.md` already records that gap.

No other live-doc mismatches on those terms were silently rewritten.
