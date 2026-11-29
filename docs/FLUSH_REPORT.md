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

- **No live 5 V face-bus references.** The only 5 V / 2.0 A / 10-module / T6–T9 / `Craig Christ` / `2026-11-23-b` hits in live files are historical descriptions of Rev B `v2` in `docs/SWEEP_NOTES.md`. Left those.
- **`docs/SWEEP_NOTES.md` t267u sims bullet** still says `sims/phase0_monte_carlo.py` was not edited and does not model pin positions. That was true of t267u; JAD-21 later added a geometry / power report block. Left as a record of that sweep, not rewritten.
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
