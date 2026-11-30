# DittoBot

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Python](https://img.shields.io/badge/python-3.x-blue.svg)](https://www.python.org/)
[![Docs](https://img.shields.io/badge/docs-living-brightgreen.svg)](docs/)
[![Mars Sim](https://img.shields.io/badge/mars--sim-v2.16-blue.svg)](sims/)

**Programmable Matter Voxel Lattice Robot** — modular cubes that dock, lock, pass power and data, and form structures. Design owned by Craig. Paper until measured. Credit follows data.

The **25 mm cell** is the main design. **Phase 0** is a separate **20 × 20 mm** sliding-pin first-article face. Do not mix the two size stacks. The Mars path is an inheritance and extension of the baseline.

![Voxel Render](Voxel_Render.jpg)

## Current state (2026-11-29)

This repository is paper, simulation, and unflashed firmware. No first coupon has been measured on a bench. Locked numbers live in [`docs/LOCKS.md`](docs/LOCKS.md) (**18** paper locks: 9 hardware / stack rules + 9 companion gates). The notes below do not invent a part number or a measured result.

### Phase 0 (20 × 20 mm first article)

- Face and release: 7075-T6 sliding-pin face, Option A release, three latch pins. See [`docs/PHASE0.md`](docs/PHASE0.md) and the public write-up in [`docs/PUBLIC_ARTICLE.md`](docs/PUBLIC_ARTICLE.md).
- Contacts: **six data pogos** on GPIO **2–7**, plus **four proposed** Rev C power pins — **ten** contacts on the face. The four power pins are proposed, not a lock. The 6→5 data-line face change is on hold.
- Bus: **12 V / 1.25 A**.
- Insertion force, as used with the locked ≤ 5 N bar, is the **peak** of a force-displacement trace. Retention is locked ≥ 1.8 N. Whether ten contacts still meet ≤ 5 N is unverified.
- Monte Carlo (`sims/phase0_monte_carlo.py`, 100,000 seeded trials): T1 99.98%, T2 99.41%, T3 99.30%, T4 99.39%, T5 99.96%, ALL-PASS **98.04%**, 702 T3 fails. Those bars are unchanged.
- Firmware: [`firmware/pulse_driver.cpp`](firmware/pulse_driver.cpp). It compiles; it has not been flashed. The thermal governor trips at **41 °C** and clears at **36 °C**.

### Logic-board platform

Locked in [`docs/BOARD_REVISION_SPEC.md`](docs/BOARD_REVISION_SPEC.md): **Seeed Studio XIAO RP2040 Plus**. LOCKS records this as a **reference note**, not a 19th lock; the count stays **18**. Optional I2C (TMP117 / INA219, both default off) is on **GPIO 20/21** via **`Wire1`**. **GPIO 29** is the Plus battery-voltage ADC only (`PIN_BAT_SENSE`).

### Power (proposed Rev C)

Recorded as proposed, except where LOCKS already freeze the 12 V / 1.25 A bus:

- Fast primary: **1.5 A eFuse**. Slow backup: **2 A** polyfuse (was 3.0 A; decided 2026-11-28). Hold versus trip current for a "2 A" polyfuse is undefined (no PN).
- T11 19/21% SoC cutoff follows the **module's own Li-ion cell**. A cell-voltage→SoC mapping is TBD; the firmware stub remains. Craig may override.
- Path and flags: [`docs/BOARD_REVISION_SPEC.md`](docs/BOARD_REVISION_SPEC.md) §6, [`docs/dittobot/POWER_ARCHITECTURE.md`](docs/dittobot/POWER_ARCHITECTURE.md), [`docs/dittobot_power_addendum_v3.txt`](docs/dittobot_power_addendum_v3.txt). The v2 addendum is a historical Rev B document and is left in place.

## Quick start

- **Phase 0 first article**: [docs/PUBLIC_ARTICLE.md](docs/PUBLIC_ARTICLE.md)
- **Phase 0 locked face**: [docs/PHASE0.md](docs/PHASE0.md)
- **Current sim status**: [docs/STATUS.md](docs/STATUS.md)
- **Full changelog**: [docs/CHANGELOG.md](docs/CHANGELOG.md)
- **Consistency / close-out notes**: [docs/FLUSH_REPORT.md](docs/FLUSH_REPORT.md)
- **2026-11-28 full-repo audit**: [docs/AUDIT_2026-11-28.md](docs/AUDIT_2026-11-28.md)
- **Test IDs:** Phase 0 uses three live numbering systems. PHASE0 / LOCKS **success tests 1–7** (snap through cycles) are locked. Monte Carlo / `DB-P0-FACE-TP-001` **T1–T5** (also **P0-T1…P0-T5**) are a subset with different IDs — T1 is soft-dock, not snap. Addendum **T8–T11** are proposed only. Phase 1 uses **P1-T***. See [PHASE0.md — Success tests](docs/PHASE0.md#success-tests-locked) and [TEST_RIG.md](docs/dittobot/TEST_RIG.md).

### How to run tests and sims

From the repo root, with Python 3:

- Repo tests (Phase 0 math, Monte Carlo checks, Rev C power unit checks, Mars sim sanity): `python -m pytest -q`
- Phase 0 Monte Carlo: `python sims/phase0_monte_carlo.py`
- Mars bacteria swarm (current scored candidate for DB-MARS-CONV-006; see [docs/STATUS.md](docs/STATUS.md)): `python sims/mars_bacteria_swarm_sim_v2_16.py`

Firmware is compiled with arduino-cli against FQBN `rp2040:rp2040:seeed_xiao_rp2040_plus`. Rev C power support is behind `-DDITTOBOT_REV_C_POWER` (default off).

## Directory structure

```
.
├── bom/                 # Bill of materials & netlist (25 mm cell; U1 is the XIAO RP2040 Plus)
├── cad/                 # OpenSCAD + SVG face plates
├── docs/                # Living design docs & specs
│   └── mars/            # Speculative Mars extensions
├── firmware/            # pulse_driver.cpp for the XIAO RP2040 Plus
├── phase0/              # Phase 0 notes & retired CAD
├── retired/             # Archived older designs, early sims, and historical sweep notes
├── sims/                # Re-runnable, seeded Monte Carlos
├── tests/               # pytest Phase 0 and sim checks
├── Voxel_Render.jpg     # Hero render
└── ...
```

## Documentation index

All current design sources live in `docs/`. Historical wording-sweep notes are in [`retired/SWEEP_NOTES.md`](retired/SWEEP_NOTES.md). The v2 power addendum stays in `docs/` as a historical Rev B file.

### Phase 0 (20 mm face) — first article, do not mix with 25 mm

| Doc | What it is |
| :-- | :-- |
| [PHASE0.md](docs/PHASE0.md) | Locked 20 mm sliding-pin face, Option A release, electrical notes |
| [PUBLIC_ARTICLE.md](docs/PUBLIC_ARTICLE.md) | Public write-up of the Phase 0 article |
| [FIRST_ARTICLE.md](docs/FIRST_ARTICLE.md) | First-article sequence for both Phase 0 and the 25 mm cell |
| [BOARD_REVISION_SPEC.md](docs/BOARD_REVISION_SPEC.md) | Locked Plus platform, pin map, proposed per-module power path |
| [HARDWARE_MAPPING.md](docs/HARDWARE_MAPPING.md) | Pin mapping, including §7 platform resolution |
| [LOCKS.md](docs/LOCKS.md) | Process locks (18 total, 9+9) |
| [dittobot/POWER_ARCHITECTURE.md](docs/dittobot/POWER_ARCHITECTURE.md) | Power-architecture paper, with a pointer to the Rev C proposal |
| [dittobot_power_addendum_v3.txt](docs/dittobot_power_addendum_v3.txt) | Proposed Rev C power pins and tests T8–T11 |
| [BENCH_TARGET_SPEC.md](docs/BENCH_TARGET_SPEC.md) | Bench target notes |
| [dittobot/TEST_RIG.md](docs/dittobot/TEST_RIG.md) | Test-rig / partner-fixture notes |
| [DISCREPANCIES.md](docs/DISCREPANCIES.md) | Open and resolved discrepancies (resolved entries are kept) |
| [FLUSH_REPORT.md](docs/FLUSH_REPORT.md) | Consistency sweeps and close-out flags |
| [MEASUREMENT_CARD.md](docs/MEASUREMENT_CARD.md) | Fill with measured data (25 mm card and Phase 0 card) |
| [OPTION_A_RELEASE_SPEC.md](docs/OPTION_A_RELEASE_SPEC.md) | Option A sliding-pin release |
| [GATE5_SUPERSEDED.md](docs/GATE5_SUPERSEDED.md) | SUPERSEDED archive of dual-cam / Gate 5 figures |

### Current baseline (25 mm cell) — main design

| Doc | What it is |
| :-- | :-- |
| [BASELINE_UPGRADES.md](docs/BASELINE_UPGRADES.md) | 2026-11-19 upgrades now standard |
| [DESIGN.md](docs/DESIGN.md) | Architecture, version ladder, lock philosophy |
| [BUILD.md](docs/BUILD.md) | Fab handoff |
| [CONTROL_APP.md](docs/CONTROL_APP.md) | Mobile + PC control system outline |
| [PAPER_STATUS.md](docs/PAPER_STATUS.md) | What is fixed without measurements |
| [COIL_REVISION.md](docs/COIL_REVISION.md) | Coil and thermal history |
| [MIN_PARTS.md](docs/MIN_PARTS.md) | Minimum kit |
| [SIM_NOTES.md](docs/SIM_NOTES.md) | Paper vs measured context |
| [dittobot/BILL_OF_MATERIALS.md](docs/dittobot/BILL_OF_MATERIALS.md) | 25 mm BOM, with a Phase 0 contrast |

### Environment and future paths

| Doc | What it is |
| :-- | :-- |
| [MARS_VARIANT.md](docs/MARS_VARIANT.md) | Mars / space hardened 25 mm path (inherits baseline) |
| [mars/](docs/mars/) | Speculative Mars extensions — seed bots, converters, bacteria swarm (DB-MARS-CONV-006), governors. Paper/sim only. |
| [EXTREME_ENVIRONMENTS.md](docs/EXTREME_ENVIRONMENTS.md) | Ocean, cryo, heat, rad, flight/exoskeleton, agency gates |
| [MODES.md](docs/MODES.md) | Application modes: flight suit, pure exoskeleton, armored shell, soft companion, vehicle, habitat (paper inheritance) |
| [dittobot/specs/FLIGHT_SUIT_HARDWARE_DRAFT.md](docs/dittobot/specs/FLIGHT_SUIT_HARDWARE_DRAFT.md) | Draft hardware breakdown of a transforming flight suit (Phases 0–5, power handoff, mode catalog). Not a lock. |
| [EX_MOD.md](docs/EX_MOD.md) | Paper extinguisher module (Phase 0 face compatible) |
| [BAR_MOD.md](docs/BAR_MOD.md) | Paper barrier module (Phase 0 face compatible) |
| [SAR_MODES.md](docs/SAR_MODES.md) | Paper Search / Rescue / Signal mode package |
| [dittobot/MODES.md](docs/dittobot/MODES.md) | Conceptual swarm feature modes: Marble (collapse/expand), Repair (cannibalize/salvage), Beacon (ping convergence). Not Phase 0 work. |
| [POST_2040_OUTLOOK.md](docs/POST_2040_OUTLOOK.md) | Scale-change modes (speculative) |
| [COMMUNITY_ENHANCEMENT_SUITES.md](docs/COMMUNITY_ENHANCEMENT_SUITES.md) | Optional zero-impact suites |
| [dittobot/specs/pleasure-mode.md](docs/dittobot/specs/pleasure-mode.md) | Pleasure Mode paper spec: configurable partner interface (human / stylized / furry profiles) on soft-companion density. Soft safety skin + 35 N interrupt mandatory. Paper until measured. |

## Re-runnable sims

- [sims/mars_bacteria_swarm_sim_v2_16.py](sims/mars_bacteria_swarm_sim_v2_16.py) — Current scored candidate for DB-MARS-CONV-006. 12/12 cells, ALL GATES PASS. See [docs/STATUS.md](docs/STATUS.md).
- [sims/phase0_monte_carlo.py](sims/phase0_monte_carlo.py) — Phase 0 docking confirmation Monte Carlo (~98% all-pass).
