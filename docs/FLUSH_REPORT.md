# Flush report (t272u / JAD-24)

Date: 2026-11-28 (America/Los_Angeles).  
Parent tip: `792780c` (public article power narrative).  
Scope: live docs, CAD text, firmware comments, and sim docstrings. `docs/dittobot_power_addendum_v2.txt`, `retired/`, and CHANGELOG history entries were left as historical. Locked Phase 0 numbers, sim outputs, and tests were not changed.

## Changed

- `docs/dittobot/BILL_OF_MATERIALS.md` — the 25 mm vs Phase 0 contacts contrast now says the Phase 0 face is six data pogos plus four proposed power pins, not "six pogo contacts" for the whole face.
- `docs/dittobot/BILL_OF_MATERIALS.md` — the assumed face-partner fixture now includes four proposed Rev C power receptacles alongside the six data contacts.
- `docs/dittobot/TEST_RIG.md` — the bench-purpose partner description matches that (six data contacts plus four proposed power receptacles).
- `docs/FLUSH_REPORT.md` — this report (new).

## Flagged (not guessed)

- **No live 5 V face-bus references.** The only 5 V / 2.0 A / 10-module / T6–T9 / `Craig Christ` / `2026-11-23-b` hits in live files are historical descriptions of Rev B `v2` in [`retired/SWEEP_NOTES.md`](../retired/SWEEP_NOTES.md). Left those.
- **[`retired/SWEEP_NOTES.md`](../retired/SWEEP_NOTES.md) t267u sims bullet** still says `sims/phase0_monte_carlo.py` was not edited and does not model pin positions. That was true of t267u; JAD-21 later added a geometry / power report block. Left as a record of that sweep, not rewritten.
- **`docs/PUBLIC_ARTICLE.md`** still says the six data pogos "carry power, ground, sense and, in Phase 1, data." That is the Phase 1 assignment on the data ring, which sits next to the new Rev C dedicated power-pin section. Not rewritten: whether Phase 1 power stays on pogos 1–4 once Rev C is approved is an open overlap, not a clearly stale whole-face count.
- **`docs/PHASE1.md` §4.1** still assigns +12 V / GND / sense to the six data-ring pogos. Same overlap with Rev C in/out pairs; not retuned.
- **Retention vs ~2.35 N** remains open (`docs/DISCREPANCIES.md` §3, `docs/BENCH_TARGET_SPEC.md`). Not closed here.
- **Insertion ≤ 5 N with ten contacts** remains unverified, pending a T1 measurement or mating-force model. Not claimed resolved.
- **`docs/PUBLIC_ARTICLE.md` compile size** is still 60,636 B flash / 9,124 B RAM; the tip flag-off build measures 60,604 B / 9,124 B. Already flagged in SWEEP_NOTES; not overwritten.
- **`docs/HARDWARE_MAPPING.md` §3.2** is cited from PHASE1 for separate contact-preload reporting, but there is no §3.2 in that file (section 3 is the 5.00 N seating spring). Not invented here.
- **PHASE1 P1-T6 inrush** "Peak ≤ 2.0 A" is an inrush transient, not the retired 2.0 A Rev B bus. Left alone.
- **README Documentation Index** lists only `PHASE0.md` under "Separate stack." `PUBLIC_ARTICLE.md` is already in Quick Start. `BENCH_TARGET_SPEC.md`, addendum v3, `TEST_RIG.md`, and this report are not in the index. The index was not expanded (it is a short pointer, not a complete inventory).
- **Relative links:** every markdown/text link target in live files exists (96 files scanned). Anchors that look like they contain `--` (from `/` or an em dash in the heading) match GitHub's slug rule; they were not rewritten. No missing-file links.
- **External URLs** (spot-checked with curl, 2026-11-28): GitHub, shields.io, Mill-Max (0914 and the low-force announcement), TI DRV8871 datasheet, and pytest docs returned 200. All four Digi-Key product URLs returned 403 (fetcher blocked, not treated as dead).

## Left alone on purpose

- `docs/dittobot_power_addendum_v2.txt` (Rev B) and `retired/` — historical.
- CHANGELOG history entries — historical.
- Locked numbers (5 N insertion, 5.00 N seating springs, 34.6 N snap, 1.8 N retention, 40 N shear, 1.25 A, 2 000 cycles, 12 V bus, 18 locks, Monte Carlo bars and seeds).
- `sims/phase0_monte_carlo.py` outputs, Mars v2.16, and `tests/` — not edited.
- Correct "six data" wording (data ring, GPIO 2–7, firmware default-off path, PHASE0 electrical, FIRST_ARTICLE contact detection, CAD "outside the 6-pogo data ring").
- Firmware comments and sim docstrings — already describe six data contacts, with Rev C power behind a flag or in the proposed check module.
- v2 typography (`2026-11-23-b`, `Craig Christ`) where it describes the historical addendum.

---

# Close-out (t281u / JAD-31)

Date: 2026-11-28 (America/Los_Angeles).  
Parent tip: `94e0942` (T11 module-cell SoC, Plus D20 fuse-status, 5 V VBUS wording).  
Scope: consistency pass, retirements, README, and this close-out section. Locked Phase 0 numbers, sim outputs, tests, `docs/dittobot_power_addendum_v2.txt` content, LOCKS body, and CHANGELOG history entries were not changed. Firmware and sims were not edited.

## Current state enforced (not reverted)

- Platform: Seeed Studio XIAO RP2040 Plus, locked in `BOARD_REVISION_SPEC.md`, reference note in LOCKS (count stays 18).
- Face: six data lines on GPIO 2–7 plus four proposed power pins (ten). 12 V / 1.25 A bus.
- Power (proposed): 1.5 A eFuse primary; polyfuse backup **2 A**. Thermal governor 41 °C trip / 36 °C clear. Insertion force = peak of the force-displacement trace. T11 cutoff follows the module cell. I2C on GPIO 20/21 via `Wire1`. GPIO 29 is the battery ADC.
- **Polyfuse mismatch flag:** Craig's t281u message said "3-amp" for the backup polyfuse. The author decision in t276u / `edfc80a` set it to **2 A** (was 3.0 A) to match the 0914 pin's 2 A continuous rating. This close-out **keeps 2 A** and does not revert that decision. Hold versus trip current remains undefined (no PN).

## Changed

- `README.md` — rewritten as a current-state overview for a cold reader: what DittoBot is in this repo, Phase 0 status, locked platform, face summary, proposed power, where the docs live, and how to run pytest / the Monte Carlo / the Mars sim. No claims beyond the repo.
- `docs/BOARD_REVISION_SPEC.md` — "incumbent" / "current board" language for the standard XIAO rephrased as the previous (superseded) platform. The 25 mm BOM still listing the standard XIAO is noted, not silently retargeted.
- `docs/HARDWARE_MAPPING.md` §7 — the I2C 28/29 "practical pairs" analysis is labeled as standard-XIAO (superseded platform) only; the current Plus map remains GPIO 20/21 via `Wire1`.
- `docs/PUBLIC_ARTICLE.md` — controller and firmware target updated to the Plus; flag-off compile size updated to **61,380 B** flash / **9,124 B** RAM (Plus FQBN). The old 60,636 B figure is retained as a historical standard-XIAO number from before the I2C remap.
- `docs/MEASUREMENT_CARD.md` — Phase 0 card only: contacts named as six data plus four proposed power pins; MCU named as the Plus; T11 noted as following the module cell. The 25 mm card's "XIAO RP2040" logic line was left alone.
- `docs/SWEEP_NOTES.md` — git-moved to `retired/SWEEP_NOTES.md`; a short pointer remains at the old path. Inbound mentions in this report now point at the retired copy.
- `docs/GATE5_SUPERSEDED.md` — SUPERSEDED archive banner added. Left in `docs/` so existing links from LOCKS, PHASE0, and related files still resolve without editing LOCKS.
- `docs/CHANGELOG.md` — one new 2026-11-28 bullet (history not rewritten).
- `docs/FLUSH_REPORT.md` — this close-out section.

## Flagged (not guessed)

- **t281u "3-amp" vs decided 2 A**, as above. Not reverted.
- **25 mm electronics lines still say "XIAO RP2040"** without Plus, including `bom/bom_netlist.txt` U1, `docs/dittobot/BILL_OF_MATERIALS.md`, `docs/DESIGN.md`, `docs/BUILD.md`, `docs/MIN_PARTS.md`, `docs/COIL_REVISION.md`, the 25 mm sections of `docs/FIRST_ARTICLE.md` and `docs/MEASUREMENT_CARD.md`, `docs/PROTOTYPE_PLAN.md`, `docs/PROTOTYPE_PLAN_25MM.md`, and `docs/dittobot/COMMUNICATION_PROTOCOL.md`. The Plus lock was recorded for the Phase 0 / firmware platform. Those 25 mm lines were **not** retargeted here, so a 25 mm U1 PN or price would not be invented. Ambiguous whether the 25 mm cell also switches to the Plus.
- **`docs/PHASE1.md` §4.1** still assigns +12 V / GND / sense to the six data-ring pogos, next to the Rev C dedicated power-pin proposal. Same open overlap flagged in the t272u section; not retuned.
- **`docs/PUBLIC_ARTICLE.md`** still says the six data pogos "carry power, ground, sense and, in Phase 1, data." Same open overlap; not rewritten.
- **Retention vs ~2.35 N** and **insertion ≤ 5 N with ten contacts** remain open / unverified.
- **`docs/HARDWARE_MAPPING.md` §3.2** is still cited from PHASE1 for separate contact-preload reporting, but there is no §3.2 in that file (section 3 is the 5.00 N seating spring). Not invented here.
- **LOCKS "count at 19" wording** in the Plus reference-note item remains flagged as self-contradictory (t280u); the count stays 18. LOCKS was not edited in this close-out.
- **Cell-voltage→SoC mapping** for T11 remains TBD. The firmware stub still does not read GPIO 29 for the gate.
- Resolved `DISCREPANCIES.md` entries were left marked resolved, not deleted.

## Left alone on purpose

- `docs/dittobot_power_addendum_v2.txt` (Rev B) — historical; not moved (prefer leaving it) and content not edited.
- `docs/LOCKS.md` and CHANGELOG history entries — not moved or rewritten.
- Locked numbers (5 N insertion, 5.00 N seating springs, 34.6 N snap, 1.8 N retention, 40 N shear, 1.25 A, 1.5 A eFuse, 2 A polyfuse, 19/21% T11, 41 °C / 36 °C, 2 000 cycles, 12 V bus, 18 locks, Monte Carlo bars and seeds).
- `firmware/pulse_driver.cpp`, `sims/`, and `tests/` — not edited.
- `docs/MILL_MAX_EMAIL_DRAFT.md` — unchanged; not sent.

## Later note (t282u)

The PUBLIC_ARTICLE / PHASE1 data-ring power overlap flagged above was closed as an overlap: Phase 1 power now uses the Rev C IN/OUT pins, and the data-ring pogos are data only. Remaining open items (v3 pair polarity, sense home, data ground return, P1-T8 redundancy) are in `docs/DISCREPANCIES.md` §8 and PHASE1 §4.1, not invented.

The missing HARDWARE_MAPPING §3.2 citation flagged above was closed in t282u by adding §3.2 from existing repo sources only (no new force numbers). The section flags that no measured preload exists.

Pointer check (t284u): PHASE1 §4.1 links to [`HARDWARE_MAPPING.md` §3.2](HARDWARE_MAPPING.md#32-contact-preload-reported-separately-from-insertion-force) and that heading exists. The close-out bullet that still says "there is no §3.2" is a historical snapshot and is superseded on that point.

Polarity (t284u, DECIDED by Craig Ralls, official): A = +12 V, B = GND on both IN and OUT pairs; OUT-A mates the partner's IN-A. DISCREPANCIES §8 polarity and data-ground items are resolved. Sense home and P1-T8 remain open.
