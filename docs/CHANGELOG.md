# Changelog

## 2026-11-28
- Close-out cleanup (t281u / JAD-31): README rewritten as a current-state overview for a cold reader (Phase 0 20 mm face, locked XIAO RP2040 Plus, six data lines on GPIO 2–7 plus four proposed power pins, 12 V / 1.25 A bus, 1.5 A eFuse primary, **2 A** polyfuse backup, 41 °C / 36 °C governor, T11 follows the module cell, 18 locks, I2C on GPIO 20/21 via Wire1, GPIO 29 battery ADC; how to run pytest and sims). Stale "current board" language on the standard XIAO, stale PUBLIC_ARTICLE compile size, and Phase 0 measurement-card MCU / whole-face contact wording were brought into line. `docs/SWEEP_NOTES.md` moved to `retired/SWEEP_NOTES.md` with a pointer left in place; `GATE5_SUPERSEDED.md` marked as a superseded archive and left in `docs/` so LOCKS links stay valid. v2 addendum, LOCKS, and CHANGELOG history were not moved or rewritten. 25 mm BOM / DESIGN / BUILD / MIN_PARTS still name the standard XIAO and were flagged, not retargeted. Craig's t281u message said a "3-amp" polyfuse; the decided backup remains **2 A** (t276u / `edfc80a`) and was not reverted. pytest: 20 passed in 0.29s. No locked numbers changed.
- Recorded T11 SoC as the module's own Li-ion cell (recommended by assistant, per Craig's request to decide (t280u); Craig may override); cell-voltage→SoC mapping TBD; 19/21 numbers unchanged. Described the Plus 5 V pad as official **USB 5 V power in/out (VBUS)** ([Seeed pin map](https://wiki.seeedstudio.com/XIAO-RP2040/#pin-map)); superseded earlier "charger input" language (2026-11-28); flagged the buck-to-5 V-pad path as unverified/at risk of USB backfeed (isolation PN TBD). Added a Type-C + cell caution quoting Seeed's standard-XIAO warning (unconfirmed for the Plus; do not hot-plug USB-C with a cell attached until verified). Assigned fuse-status to Plus **D20 / GPIO 13** (`PIN_FUSE_STATUS`, Rev C flag, input-only) after checking the official Plus schematic; flag-off firmware behavior unchanged. Flag-off Plus FQBN compile (arduino-cli 1.6.0, arduino-pico 6.4.0, `-Wall -Wextra`, no warnings): **61,380 B** flash / **9,124 B** RAM, .bin sha256 `e36f151787b67dececdc02eb3824093bf1ce4019d4e03be213adc01971939f66` (unchanged vs the previous Plus flag-off image, because the new pin code is behind `DITTOBOT_REV_C_POWER`). `LOCKS.md`: Plus stays a reference note, count stays 18 (recommended by assistant per t280u; a "count at 19" wording was self-contradictory and is flagged).
- Locked the logic-board platform as the Seeed Studio XIAO RP2040 Plus (Decided by Craig Ralls) and remapped firmware I2C to GPIO 20/21 on I2C0 via `Wire1.setSDA` / `setSCL`. GPIO 29 is the battery-voltage ADC only (no longer a Rev C spare); `PIN_BAT_EN` (GPIO 24) is a define only. Six data pogos stay on GPIO 2–7 (GPIO 5 via D19); the 6→5 face change is on hold. Official Plus specs recorded: operating temp **−20 to 70 °C** (wiki −40 to 85 noted); **5 V** is the PMIC / charger INPUT, Li-ion cell is **3.7–4.2 V** (5 V must not be applied to the cell); prices USD **$4.90** (CN/DE) and **$5.99** (US) as of 2026-11-28. Added a PROPOSED per-module 12 V / cell power path (BOARD_REVISION_SPEC §6; pointer in POWER_ARCHITECTURE and a v3 revision note). `LOCKS.md` has a reference note only (count stays 18). Flag-off compile, arduino-cli 1.6.0 / arduino-pico 6.4.0, `-Wall -Wextra`, no warnings: **61,380 B** flash / **9,124 B** RAM on both `rp2040:rp2040:seeed_xiao_rp2040` and `rp2040:rp2040:seeed_xiao_rp2040_plus` (was **60,604 B** / 9,124 B; previous .bin sha256 `67e8cc010627e157eee02d53a591d2aa3565adb4258c7d29c521e83f0a7480cb`; new standard-XIAO FQBN .bin `21242a8d8e4e20bd74f5e54c41a790fd0c9cd52124af43c2ff2ee7e8dd943a9c`, Plus FQBN .bin `e36f151787b67dececdc02eb3824093bf1ce4019d4e03be213adc01971939f66`). Mill-Max email draft unchanged (not sent; no reply).
- Recorded author decisions (Decided by Craig Ralls, 2026-11-28): keep locked ≥ 1.8 N retention and take the lower-force spring route, with a pre-order gate that Mill-Max #72 mid-stroke force (35 gf catalog vs 45 gf announcement) must be confirmed in writing before any part is selected or ordered (no vendor contact in this pass); 1.5 A eFuse stays the fast primary; the slow-backup polyfuse is **2 A** (was 3.0 A) to match the 0914 pin's 2 A continuous rating (DISCREPANCIES §4–§5; PHASE1 §4.2 clarifier; addendum v3 revision note; v2 not edited). Hold vs trip current for a "2 A" polyfuse is flagged undefined. Platform chosen: Seeed Studio XIAO RP2040 Plus (GPIO 5 on D19; I2C0 on GPIO 20/21; GPIO 29 no longer spare if Plus battery sense is used). Firmware not remapped; follow-up needed. Pico / five-line options superseded. Updated BENCH_TARGET_SPEC, BOM, BOARD_REVISION_SPEC, HARDWARE_MAPPING §7, PHASE0, TEST_RIG, and the proposed Rev C `POLYFUSE_MA` constant. No locked numbers changed.
- Added `docs/BOARD_REVISION_SPEC.md` (PROPOSED): GPIO 5 is not pinned out on the XIAO RP2040, GPIO 6/7 I2C clash, consolidated pin/power constraints, and a candidate-board ordering checklist. Cross-linked from HARDWARE_MAPPING §7 and DISCREPANCIES. No locked numbers, firmware, or face geometry changed.

## 2026-11-27
- Review fixes: firmware/pulse_driver.cpp compile typos (`uvint8_t`/`uvint32_t` → `uint8_t`/`uint32_t`; correction: commit `7183b4d` added only a comment claiming this, the typos were actually fixed in `72f0096`), README + STATUS.md pointed at v2.16 as scored candidate (v2.12–v2.16 were committed but docs still said v2.11), test_phase0_math.py now imports and exercises the real Monte Carlo module instead of asserting bare constants.
- Added requirements.txt (pytest, flake8) so CI install step resolves.
- Paper modules flushed to docs/: EX-MOD (extinguisher, DB-EX-MOD-001), BAR-MOD (barrier, DB-BAR-MOD-001), SAR mode package (Search / Rescue / Signal, DB-SAR-MODE-001). All three Phase 0 face-compatible, inherit locked 20 mm face + Nd disc hold + 40 N shear / 2,000-cycle envelope. Cross-linked from MODES.md, PAPER_STATUS.md, and README index. Performance claims deferred until Phase 0 face article exists and measurement card is filled.

## 2026-11-26
- Repo organization: moved CHANGELOG.md, STATUS.md, and PUBLIC_ARTICLE.md into docs/ for a cleaner root. Polished README with badges, directory structure, and quick links. Funky fresh layout.

## 2026-11-24
- DB-MARS-CONV-006 v2.10 standalone sim pushed: scavenging 5e-3 (above 2e-3 plausible ceiling), D re-solved to 8.72 sols; per-cell oxidative override on moderate 1.50% only, 0.97 -> 0.99808, data-fitted extrapolated from D. radiodurans chronic-irradiation survival (Venkateswaran 2000; Daly 2011). 12/12 cells ALL GATES PASS, 0 freeze crossings, 0 chlorite hits across 2,880 runs (seed 42). Ablations: scav 1e-3 + fitted ox 12/12; ox 0.97 + scav 5e-3 12/12; REF v2.9 bit-exact reproduction (0/2,880 differing runs). Old sims (base, v2.1) moved to retired/. File: sims/mars_bacteria_swarm_sim_v2_10.py. README sim link corrected from v210 to v2_10.
- Phase 0 face rev 2026-11-24: dust-shield groove (OD 2.60, depth 0.30), proud lip (OD 3.00, height 0.40), BeCu wiper blade (0.15 thick, 2.20 wide, 0.50 proud), interlock barb (0.25 undercut at 1.5 mm, 0.40 axial height). Dock model: wiper alone clears 12 yrs (tear 20.99); stacked wiper+interlock 22.06 yrs at 8-yr tau. Dimensions and CAD headers synced.
- Option A release spec added at docs/OPTION_A_RELEASE_SPEC.md; short stub removed. 25 mm M4/M8 bars reframed off retired cam numbers.
- docs/README.md duplicate removed (byte-identical to root README).

## 2026-11-23
- LAT_OFFSET_SIGMA_MM 0.65 → 0.55 in phase0_monte_carlo.py: all-pass 96.62% → 98.04%, T3 97.87% → 99.30%, T3 fails 2 133 → 702 (100k trials). Synced test_phase0_math.py, cad/voxel_cell_phase0_30mm_dualcam.scad header, and docs/PHASE0.md.
- T3 failure forensics in phase0_monte_carlo.py: logs shear misses with relative velocity, lateral offset, capture-spring rate; ranks top 10 by composite score (vel 0.45, offset 0.35, spring deficit 0.20). Shear model now degrades with velocity and offset, improves with spring seating force.
- Sync all-pass rate 96.79% → 96.47% across test_phase0_math.py, cad/voxel_cell_phase0_30mm_dualcam.scad header, and docs/PHASE0.md after fresh 100k-trial re-run (T1 99.98, T2 99.41, T3 97.70, T4 99.39, T5 99.96).
- Fix phase0_monte_carlo.py: broken counts line in main() replaced with per-test tally (T1–T5) plus all-pass rate over 100k seeded trials.
- Correct README: test count was 16, actual is 5 Phase 0 math tests — updated status line, CI description, and added phase0 sim to start-here table and layout.
- Repo polish: root README cleaned (layout section, CI/tests/sims status lines, traceable sim link). docs/README.md converted to tables for scanability. Mars bacteria spec synced to v1.3 with backsolved parameters. mars_bacteria_swarm_sim.py pushed to sims/ — seeded, re-runnable, 240 runs, 73% clear rate, mean 311 sols.
- Unit-1 CI: fixed IK mirror-symmetry bug (copysign beta flip), patched Python test to match. 16/16 tests passing on main.
- DittoBot CI: pytest + flake8 on every push/PR. Phase 0 math tests + issue templates added.

## 2026-11-22
- Mars path tightened: executive summaries, units on every number, cited constants across all nine DB-MARS specs. Index gained key-number column.
- Bacteria swarm spec v1.3: backsolved parameters documented (1.5 kg/unit/sol, 6.3-sol doubling, 50% survival center, billion-unit inoculum, seed 42). 96-sol figure now traceable as ~2.6 percentile optimistic edge, not average.
- Consistency flush: Mars folder indexed, root + docs READMEs cross-link, DittoBot stated as main design throughout.

## 2026-11-21
- Phase 0 revision: 30 mm dual-cam staggered face (supersedes frozen 20 mm 4×EPM hybrid).
- NdFeB N52 Ø6.0 × 6.0 mm magnet, 40-turn 34 AWG coil (~0.75 Ω), sized for release not hold.
- Dual 8 mm radius cams, staggered corners (8,8)+(22,22), steel-backed polymer tips, 8 mm contact width. Hertzian 35.4 MPa, margin 1.98×.
- Two-pin latch + ~1/3 g retraction actuator. 5 N seating spring.
- Full sim battery: 26/26 passed. Shear 5 028 N (126× target), snap 34.6 N, release net +65.7 N, thermal < 1.5 K, mass 9.2 g, cam wear 0.19 µm / 2 000 cycles.
- Updated PHASE0.md, MEASUREMENT_CARD.md (new Phase 0 card section), LOCKS.md (18 locks, 9+9).
- 30 mm face size committed as shrink-down reference article.
- Paper only. Credit follows measured data.

## 2026-11-19
- Unified 25 mm baseline to SmCo 2:17 Ø7.5 mm residual hold + axial pin + potting + pulse-only.
- Synced BOM, firmware comments, force_sweep.py, COIL_REVISION.md, LOCKS.md, PHASE0 cross-reference, and README.
- Clarified pulse bank: 36 V nominal into DRV8871 (stay under 45 V absolute maximum).
- Added thermal governor stub in firmware/pulse_driver.cpp.
- Paper only. Credit follows measured data.

## Earlier
- 2026-11-06: Parallel-strand thermal notes and carbide shim.
- 2026-09: Initial geometry lock and first-pass retirement.
