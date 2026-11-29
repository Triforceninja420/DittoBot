> Relocated from `docs/SWEEP_NOTES.md` on 2026-11-28 (JAD-31 close-out). This is a historical wording-sweep record, not a living current-state document. A pointer remains at [`docs/SWEEP_NOTES.md`](../docs/SWEEP_NOTES.md).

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

- **Partner / fixture "six contacts"** in `docs/dittobot/BILL_OF_MATERIALS.md` and `docs/dittobot/TEST_RIG.md` was clarified as *data* contacts for locked tests T1–T7. JAD-20: `TEST_RIG.md` now has a short proposed section for four fixture power receptacles (mating targets, PNs TBD, mirrored for a facing fixture, wired to the 12 V / 1.25 A bench supply through the polyfuse; pulse bank never connected). Still pending formal Rev C approval.
- **Phase 0 BOM pogo row** still prices the six data contacts as ASSUMED / TBD (no in-repo data-pogo PN). JAD-20 added four proposed power-pin rows (IN-A/B, OUT-A/B) with TBD/PROPOSED part numbers and a comparable estimate from a 2026-11-28 Digi-Key listing of Mill-Max `0914-0-15-20-77-14-11-0` ($1.19 qty-1; $4.76 for four). That pin is not a selected part: plunger 1.07 mm vs Rev C 1.00 mm, catalog current 2 A vs Mill-Max's own 5.6 A derated figure, and a 0.74 mm PCB hole vs a face-plate mount. A 1.27 mm-pitch strip was considered and rejected as a mismatch with Rev C's 2.5 mm pair pitch.
- **`docs/PUBLIC_ARTICLE.md` Contacts table and first coupon** were updated to include the four proposed power pins (IN-A, IN-B, OUT-A, OUT-B, r = 8.60 mm at 30°/210°, pending formal Rev C approval), consistent with the FIRST_ARTICLE recommendation. The locked data-ring row is unchanged. “It compiles” is kept.
- **`firmware/pulse_driver.cpp`** detects six data contacts on GPIO 2–7 only unless built with `-DDITTOBOT_REV_C_POWER` (JAD-19, default off). With the flag, it adds PROPOSED Rev C power-pin support: GPIO 27 (A1) `PWR_IN_SENSE` through an assumed divider, GPIO 28 (A2) `PWR_OUT_EN` to an assumed load switch, GPIO 29 (A3) spare. Still stubbed or assumed (no repo spec): the divider ratio (build must supply `DITTOBOT_PWR_SENSE_DIV_RATIO`), the load switch, the SoC source (serial `S<n>` stub; unknown SoC means power-out off), charger vs module (always "live, unknown"; Phase 1 ID exchange is a candidate), and a fuse-status line (none). The over-1.25 A cut needs `-DDITTOBOT_REV_C_INA219_ON_POWER_OUT` plus `USE_INA219 = true`, and assumes the INA219 shunt is in the power-out path. T11 at exactly 20% holds the previous state. Power-out is gated on the whole SoC rule even when power-in is present, which would also cut chain pass-through at low SoC; the addendum is unclear on whether that is intended.
- **Firmware compile typos** were fixed in `72f0096` (`PIN_CONTACT` and `enum FaceState` closers, `uvint8_t` / `uvint32_t` → `uint8_t` / `uint32_t`). Commit 7183b4d had only added a comment claiming the fix. The firmware header comment now points at `72f0096`.
- **GPIO 5 and GPIO 6/7** are documented as open hardware issues in [`docs/HARDWARE_MAPPING.md` §7](../docs/HARDWARE_MAPPING.md#7-open-hardware-issues-xiao-rp2040-gpio). GPIO 5 (contact index 3) is not pinned out on the XIAO RP2040 and is not reassigned; a fix needs a different MCU or a board revision. GPIO 29 is the only spare pad and is reserved under `DITTOBOT_REV_C_POWER`. GPIO 6/7 are the default `Wire` pins and also data contacts; optional TMP117 / INA219 clash only if fitted. With Rev C on, no free legal I2C pair remains on this board. Same board-revision fix. Remap facts cited from arduino-pico 6.4.0 `Wire.cpp` / `wire.rst`.
- **`docs/FIRST_ARTICLE.md` §4 thermal threshold** was 60 °C / clear at 55 °C; it now matches the firmware and PHASE0 at **41 °C** with 5 °C hysteresis (clears at 36 °C). Other “60 °C” hits were checked: `MEASUREMENT_CARD.md` “Snap at 60 °C” and PHASE0 success test 1 (“off-axis and 60 °C still holds”) are the elevated-temperature snap check, not the governor trip, and were left unchanged.

## Consistency pass

Checked: 12 V face bus, 1.25 A, T8–T11 (proposed power tests), Craig Ralls (author lines), 2026-11-23b, max 8 modules at 1.25 A, chamfer 1.00, ridges 1.00 × 1.00, capture ±2.00, pulse bank 36–48 V.

- **Soft-dock 2.5 mm / 7°** is a locked test gate, not the Capture lateral feature (±2.00). It was not changed.
- **`docs/PUBLIC_ARTICLE.md` prose** "from up to 2.5 mm off-centre and 7° off-angle" is that soft-dock window, not the Capture lateral ±2.00 mm row (already 1.0 mm chamfer / 1.0 × 1.0 mm ridges / ±2.00). Left unchanged.
- **Rev B `v2`** still has max 10 modules at 2.0 A, 5 V, T6–T9, `Craig Christ`, and `2026-11-23-b`. Historical; left unchanged. Live Rev C `v3` has max 8 modules at 1.25 A, 12 V, T8–T11, `Craig Ralls`, and `2026-11-23b`.
- **Pulse bank 36–48 V** is consistent in the live docs. The only remaining "30–48 V" mention is the resolved note in `docs/DISCREPANCIES.md`.
- **`docs/PHASE1.md` electrical-section citation.** JAD-20 added `## Electrical` to `docs/PHASE0.md` (GitHub anchor `#electrical`) so the citation has a heading to resolve. PHASE1's citation text (not a markdown link) is now: `docs/PHASE0.md` electrical section — "Contact assignment (pogo 1, 2 = +12 V; 3, 4 = GND; 5 = 12 V sense; 6 = spare / AGND sense); 3.0 A auto-reset polyfuse (headroom above 1.25 A, per addendum v3); INA219 shunt; TMP117 + NTC" (was 1.5 A in earlier PHASE1 draft). The new subsection covers the 12 V / 1.25 A bus, the 3.0 A polyfuse as headroom, GPIO 2–7, the four proposed power pins, quoted soft-dock / hard-lock electrical behavior, and a pointer to `POWER_ARCHITECTURE.md`. It does **not** adopt the Phase 1 pogo assignment or the 3.0 A polyfuse as locked Phase 0 values; those stay as Phase 1 states them. `TEST_RIG.md` was updated to point at the new section.

No other live-doc mismatches on those terms were silently rewritten.

## 3.0 A polyfuse / typo-note / sim sweep (t267u)

- **Fuse references** now say the 3.0 A auto-reset polyfuse (headroom above 1.25 A, not an operating rating; was 1.5 A in earlier PHASE1 draft) in `docs/PHASE0.md` Electrical, `docs/dittobot/TEST_RIG.md` (equipment row, pogo-assignment note, bench-supply path, fusing note) and `docs/dittobot/BILL_OF_MATERIALS.md` (25 mm face-bus fuse row), and in the PHASE1 citation quoted above. The BOM row is in the 25 mm table; it is still a proposed, unpriced line.
- **Deliberately not changed (different quantities, still 1.5):** `docs/PHASE1.md` §4.2 eFuse current-limit trip 1.5 A and §4.5 F-OC "> 1.5 A"; `docs/HARDWARE_MAPPING.md` `T4_CURRENT_MU` 1.5 A (T4 bus-capability Monte Carlo input, gate ≥ 1.25 A) and the shear safety factor ≥ 1.5. The PHASE1 trip is a load-switch / eFuse limit, which is a separate part from the polyfuse; whether that trip should also move is an open design question, not decided here.
- **Typo notes** now point at `72f0096`: the `docs/CHANGELOG.md` 2026-11-27 "Review fixes" entry claimed the firmware typo fix; it now notes that `7183b4d` added only a comment and the fix landed in `72f0096`. The `7183b4d` reference in the typo bullet above is kept as history.
- **`docs/PUBLIC_ARTICLE.md` compile size** (60,636 B flash / 9,124 B RAM) is **not** changed. The current tip, flag off, same toolchain (arduino-cli 1.6.0, arduino-pico 6.4.0, `rp2040:rp2040:seeed_xiao_rp2040`) measures 60,604 B flash / 9,124 B RAM; the 32-byte difference could not be reproduced from any recorded source state, so the article figure is flagged rather than overwritten.
- **Sims.** `sims/phase0_monte_carlo.py` and the Mars sims do not model voltage, current, pin positions, fuses or skin temperature, so they were not edited. A separate, proposed-only `sims/phase0_rev_c_power_check.py` (with `tests/test_phase0_rev_c_power.py`) checks the Rev C arithmetic: 8 × 50 mΩ × 1.25 A = 0.5 V chain drop, the T9 3-module chain ≥ 11.5 V (2-hop and conservative 3-hop reading), T11 SoC hysteresis (off ≤ 19 %, on ≥ 21 %), the four-pin coordinates from addendum v3, the 3.0 A polyfuse headroom and the 41 °C / 36 °C governor numbers, and cross-checks the firmware constants. It is not part of the scored Monte Carlo and is not a locked bar. The T9 hop count (2 or 3 pass-throughs) is ambiguous in the addendum; both readings pass.
- **Sim temperature / current meanings left alone:** T4 1.25 A soak and `T4_CURRENT_MU` 1.5 A, the 60 °C snap in `MEASUREMENT_CARD.md` and PHASE0 success test 1, and the 25 °C Mars habitat.

## Insertion-force definition and retention flag (t269u)

- **Insertion force** is now defined in the live docs as the peak force measured during mating: the maximum of a force-displacement trace over the stroke, not the arithmetic sum of every pin's rated spring force. This matches standard connector measurement practice. The locked ≤ 5 N bar, the 5.00 N seating-spring figure, snap 34.6 N, and retention ≥ 1.8 N are unchanged.
- The definition was added at: `docs/PHASE0.md` (Capture, after the unchanged "Insertion force 5 N" bullet), `docs/LOCKS.md` (a reference note after the frozen list of 9; lock line 2 is verbatim and the lock count stays 18), `docs/PHASE1.md` §4.1 (the old "Contact preload adds to the 5.00 N seating budget" sentence, rewritten so preload is reported separately and is not summed into insertion force), `docs/MEASUREMENT_CARD.md` (insertion-force row notes), `docs/dittobot/TEST_RIG.md` (P0-T1 procedure step 4), `docs/SIM_NOTES.md`, and `cad/DittoBot_Phase0_FacePlate_Dimensions.txt`. Monte Carlo comments only; printed output is unchanged.
- **Do not read this as proof that ≤ 5 N still holds.** Peak force still includes the compressed pogo springs. The four proposed power pins alone are ~2.35 N at mid stroke (4 × 60 gf, comparable Mill-Max 0914). Added to the 5.00 N seating springs (and any data-pogo force, which is TBD) that would be a sum, not a peak; whether the measured peak stays ≤ 5 N is unverified, pending a T1 measurement or a mating-force model.
- **Retention flag.** The same ~2.35 N mid-stroke figure **exceeds** the locked ≥ 1.8 N release-retention bar if the two are treated as a simple opposing sum (2.35 N > 1.8 N). An earlier note that 2.35 N is "below" 1.8 N is incorrect. Retention needs the same peak-versus-sum clarification, and a direction clarification (insertion is a compressive peak during mating; retention is a hold / pull-apart bar). Pending Craig's decision. The 1.8 N bar is unchanged. Also logged as an open item in `docs/DISCREPANCIES.md` §3.
