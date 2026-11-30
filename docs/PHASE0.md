# DittoBot / Voxel Box — Phase 0 Single-Face Demonstrator

## Executive Summary

- **Problem:** Prove one docking face works in hardware before committing to the 25 mm lattice.
- **Approach:** 20 mm face (size committed 2026-11-23), 7075-T6 plate, NdFeB N52 magnet, Option A sliding-pin release, three hardened steel latch pins, 5 N seating spring, ten pogo contacts total (six data plus four proposed power: a power-in pair and a power-out pair, per addendum v3).
- **Key numbers:** Snap 34.6 N. Soft-dock ≥90% at ≤2.5 mm. Shear 5 028 N simulated on the earlier 2-pin build, not a 3-pin measurement (40 N target). Release: magnet-pull retention ≥ 1.8 N via Option A sliding pin. Thermal <1.5 K at 0.44 W. Mass 9.2 g. Cycles locked at 2 000 (3 000 stretch goal).
- **Open risks:** Epoxy is the only aging component. First-article metrology is recommended before full stack-up. Native STEP/IGES and KiCad exports are honest gaps.
- **Status:** Frozen until measured ON/OFF/current/temperature/cycle data are published. Revision 2026-11-23b.

Design owned by Craig. Started Nov/Dec 2025. Programmable matter.

**This file is the locked 20 mm sliding-pin face** (face size committed at 20 mm on 2026-11-23; was 30 mm). Dual-cam era retired 2026-11-23b — see `docs/GATE5_SUPERSEDED.md`.

> **Face-size note (2026-11-23, Craig):** the Phase 0 face size is committed at **20 mm**, matching `sims/phase0_monte_carlo.py` ("same 20 mm face article"). Geometry tables dimension 20.00 × 20.00 mm; corner mounts per `cad/voxel_cell_phase0_20mm.scad`.

It supersedes the frozen 20 mm hybrid face (4× Ø5 EPM, 1.8 mm pin) from earlier revisions.
It is **not** the 25 mm cubic cell in this repository (`README.md`, `docs/BASELINE_UPGRADES.md`, `cad/voxel_cell.scad`). Phase 0 tests the 20 mm face. The 25 mm cube is the cell body spec.
Do not paste 25 mm coil, driver, magnet, or hold numbers into this document.
Do not paste these Phase 0 numbers into the 25 mm files.

> **Option A note (2026-11-23, Craig):** Phase 0 release is the sliding-pin architecture defined in `docs/OPTION_A_RELEASE_SPEC.md` — magnet-pull retention (≥ 1.8 N), single Ø2.0 mm sliding pin, no cams on the face. Cams are deferred to Option A / the 25 mm cell and documented as superseded in `docs/GATE5_SUPERSEDED.md`.

Public parent: `DittoBot_Phase0_Face_Public_Spec.docx`  
CAD / drawings in this repo: `cad/voxel_cell_phase0_20mm.scad`, `cad/DittoBot_Phase0_FacePlate_20mm.svg`, `cad/DittoBot_Phase0_FacePlate_Dimensions.txt`, and `tools/phase0_estimate.py`.  
A `Phase0_Independent_Fab_Package/` (v0.2, 2026-09-08) is cited in earlier text; it was never committed to this repository (full git history has no such path) and is not reconstructed here.  
Aluminum plate package: `DittoBot_Phase0_Aluminum_FacePlate_Package_v0.1.txt` (offline package, not in this repo).

Status: **frozen** until measured ON / OFF / current / temperature / cycle data are published.

Revision: **2026-11-23b** — Option A sliding-pin release (cams retired), 6 mm NdFeB, 20 mm face (was 30 mm). Monte Carlo 100k trials: all-pass 98.04%, T3 pass 99.30%, 702 T3 fails (LAT_OFFSET_SIGMA_MM 0.65→0.55). First-article metrology added as recommended check. **Cycle spec locked at 2 000; 3 000 listed as epoxy-dependent stretch goal.** T3 acceptance window: lat ≤ 1.5 mm, vel ≤ 0.5 m/s.

---

## What Phase 0 is

One docking face. Prove snap-in capture, Option A sliding-pin release, pin latch, contacts, and thermal on hardware.
Not a cube. Not a swarm. Not the GitHub 25 mm cell.

Design philosophy: prove the mechanism at a hand-assemblable scale, then shrink the lattice. 20 mm is the committed face size (2026-11-23); the 30 mm plate was the earlier reference article. Density is a later problem.

| Item | Locked value |
| :--- | :-------- |
| Envelope | 20.00 × 20.00 mm square face (committed 2026-11-23) |
| Plate | 7075-T6 (upgraded from 6061-T6, CAD rev 2026-11-23), 1.00 mm nominal (accept 0.80–1.20) |
| Magnet | NdFeB N52, Ø6.0 × 2–3 mm disc (coil release-only; Alnico off this cell), axial, centered |
| Coil | 40 turns, 34 AWG, ~0.75 Ω cold, sized for release not hold |
| Snap (axial pull) | 34.6 N simulated at 0.5 mm gap |
| Seating spring | 5.00 N total (4× non-magnetic phosphor-bronze or BeCu springs, 1.0 N/mm combined rate, 5 mm preload) |
| Latch | 3× hardened steel pins (third pin opposite the pair, CAD rev 2026-11-23); shear capacity ~5 028 N simulated on the earlier 2-pin build, not a 3-pin measurement |
| Release | Option A sliding pin, Ø2.0 mm single axial; magnet-pull retention ≥ 1.8 N; no cams on face |
| Soft-dock | ≥ 90 % capture at ≤ 2.5 mm lateral, ±7° angular |
| Insertion force | 5 N |
| Shear target | ≥ 40 N (simulated 5 028 N on the earlier 2-pin build, 126× margin; not a 3-pin measurement) |
| T3 acceptance window | lat ≤ 1.5 mm, vel ≤ 0.5 m/s |
| Thermal | < 1.5 K rise at 0.44 W pulse-duty |
| Mass | 9.2 g module total |
| Cycles | **2 000 dock / undock (locked spec)** |
| Stretch goal | 3 000 cycles — requires epoxy swap or mechanical tip backup; not required for Phase 0 lock |
| Environmental | stainless or black-oxide/nitride on hardened pin cores |

The 25 mm cell uses a single centered Ø8.2 pocket, NdFeB disc Ø6.0×2–3 mm residual hold with coil as release-only (Alnico retired from this cell), parallel AWG 36, DRV8871 pulse from a 36 V bank, axial pin, and cavity potting. Those parts do not belong on this face.
The retired 20 mm face used 4× Ø5 AlNiCo/NdFeB EPMs and a 1.8 mm pin. Superseded by this revision. The dual-cam face (rev 2026-11-21) is retired — `docs/GATE5_SUPERSEDED.md`.

---

## Why the redesign (simulation findings, 2026-11-21)

Full battery of 24 tests on the prior 6 mm magnet build: 23 passed. Failures were release (coil field only 0.7% of magnet coercivity — could not break 34 N residual) and cam contact stress (50 MPa vs 70 MPa yield, 1.4× margin).

Fixes applied in rev 2026-11-21:

1. **Release:** dual staggered cams replace the single 16 mm cam. Two 8 mm cams on opposite corners give two contact points and a mechanical advantage the single cam lacked; release net +65.7 N.
2. **Cam stress:** steel-backed polymer tips drop Hertzian contact stress to 35.4 MPa (margin 1.98× over 70 MPa yield).
3. **Latch:** third pin added opposite the pair for symmetric shear distribution.
4. **Plate:** 7075-T6 upgraded from 6061-T6 for shear margin.

Rev 2026-11-23b retired the cams: Phase 0 release is now the Option A sliding-pin architecture (magnet-pull retention ≥ 1.8 N, single Ø2.0 mm sliding pin). Cam-era numbers (65.7 N net, 16.05 bore, 0.19 µm wear, Hertzian 35.4 MPa) are archived in `docs/GATE5_SUPERSEDED.md` and do not apply to the current build.

---

## Geometry (20 mm face, rev 2026-11-23b)

### Plate

- 7075-T6 aluminum, 1.00 mm nominal thickness (accept 0.80–1.20)
- Envelope exactly 20 × 20 mm
- Edge break 0.20–0.30 mm
- Flatness target ≤ 0.10 mm
- Four corner mounts, OD 1.70 mm (M1.4/M1.6 clearance), centers per `cad/voxel_cell_phase0_20mm.scad` (re-derived for 20 mm envelope; old ±12.80 was 30 mm)

### Magnet + coil (centered, axial)

- NdFeB N52, Ø6.0 × 2–3 mm disc (coil release-only; Alnico off this cell)
- Pocket Ø8.2 × 4.0 mm (blind back intact as heat spreader), +0.10 on diameter
- Coil: 40 turns 34 AWG, ~0.75 Ω cold, DRV8871 driver, sized for I_release, pulse-only, zero hold current

### Release (Option A sliding pin — cams deferred)

- Single Ø2.0 mm sliding release pin, axial
- Magnet-pull retention ≥ 1.8 N
- No cam bores on Phase 0 face

### Latch pins (3)

- Pin OD 1.80 mm, bore OD 1.85 mm
- Engagement ≥ 3.00 mm into mating receptacle; receptacle depth ≥ 2.5 mm (Craig, 2026-11-23 — plate is 1.0 mm, pin travels 3.0 mm, so 2.5 mm gives margin on both faces)
- Positions per `cad/voxel_cell_phase0_20mm.scad` (r 7.45 at 73° / 155° / 328°)
- Combined shear ~5 028 N simulated on the earlier 2-pin build (126× the 40 N target); not a 3-pin measurement

### Seating spring

- 5.00 N total (4× non-magnetic phosphor-bronze or BeCu springs, 1.0 N/mm combined rate, 5 mm preload)
- Material: non-magnetic only

### Contacts (6 data)

- Ring radius 6.25 mm
- Hole OD 1.10 mm (accept 1.00–1.20)
- Angles: 50 / 110 / 170 / 230 / 290 / 350
- Keep-out ≥ 1.50 mm from magnet pocket edge and pin bores
- Wipe 0.30–0.50 mm

### Capture

- Lateral ±2.00 mm, angular ±6–7°
- Chamfer 1.00 mm
- Side ridges 1.00 high × 1.00 wide
- Insertion force 5 N

**Capture vs soft-dock pass bar (clarifying note, numbers unchanged).** The Capture bullets above (lateral ±2.00 mm, angular ±6–7°) are the face-feature / design-target window (chamfer and ridges). The locked soft-dock success test is ≥ 90 % capture at ≤ 2.5 mm lateral, ±7° angular, insertion ≤ 5 N. The Capture figures are a tighter design target than that pass bar. They are not a second pass bar, and they do not retune the locked test.

**Insertion-force definition.** Insertion force is the peak force measured during mating: the maximum of a force-displacement trace over the stroke. It is not the arithmetic sum of every pin's rated spring force. This matches standard connector measurement practice. The locked 5 N bar is unchanged. The definition alone does not guarantee ≤ 5 N with the four proposed power pins (~2.35 N at mid stroke for a comparable Mill-Max 0914, plus the 5.00 N seating springs and any data-pogo force, which is TBD): peak force still includes the compressed pogo springs. Whether the article meets the bar is **UNVERIFIED**. Before insertion (peak ≤ 5 N with ten contacts) or retention (≥ 1.8 N against the catalog ~2.35 N push-apart / lower-force route) may be marked verified, run a bench mating-force measurement per [`BENCH_TARGET_SPEC.md`](BENCH_TARGET_SPEC.md) §3, or produce an FEA / mating-force model. Catalog sums are not a substitute. No new force number is invented here.

Approach placement: 0.42 mm at 1-sigma (HARDWARE_MAPPING §1.2, contributor A).
Gates: T3 lat 1.5 mm, vel 0.5 m/s, spring 5.00 N, shear bar 40 N, all-pass 98.04%.

Mass: 9.2 g module. Thermal < 1.5 K at 0.44 W pulse-duty. Cycles: 2 000 dock/undock.


## Electrical

A short subsection so the Phase 1 inheritance row that cites a "`docs/PHASE0.md` electrical section" has a heading to resolve. It does not retune locked mechanical numbers, and it does not invent a new contact assignment.

### Face bus and protection

- The Phase 0 face bus is **12 V at 1.25 A**, consistent with `PHASE1.md`, `DESIGN.md`, and [`docs/dittobot/POWER_ARCHITECTURE.md`](dittobot/POWER_ARCHITECTURE.md).
- A **2 A** auto-reset polyfuse per module is headroom above that 1.25 A operating current, not a 2 A operating rating (was 3.0 A; decided 2026-11-28 by Craig Ralls to match the 0914 pin's 2 A continuous rating) ([`docs/dittobot_power_addendum_v3.txt`](dittobot_power_addendum_v3.txt) §3, proposed Rev C).
- The **36–48 V pulse bank is never on any face contact** ([LOCKS.md](LOCKS.md), [PHASE1.md §4.2](PHASE1.md#42-voltage-and-current-limits), `firmware/pulse_driver.cpp`).

### Six data pogo contacts

`firmware/pulse_driver.cpp` reads the six data pogos on **GPIO 2–7**, active low when mated. That is presence detection, not a power path.

Six data pogos stay on GPIO 2–7. On the locked XIAO RP2040 Plus, GPIO 5 is the D19 pad, and optional I2C (TMP117 / INA219) is on GPIO 20/21 via `Wire1`. The standard-XIAO issues (GPIO 5 not pinned out; GPIO 6/7 also default `Wire`) are documented in [`docs/HARDWARE_MAPPING.md` §7](HARDWARE_MAPPING.md#7-open-hardware-issues-xiao-rp2040-gpio) as the reason the Plus was chosen. The 6→5 data-line face change is on hold.

`PHASE1.md` cites this section for the 12 V / 1.25 A bus, the proposed Rev C power pins, a 2 A auto-reset polyfuse (headroom above 1.25 A, per addendum v3; (was 3.0 A; decided 2026-11-28 by Craig Ralls to match the 0914 pin's 2 A continuous rating); was 1.5 A in an earlier PHASE1 draft, then 3.0 A), an INA219 shunt, and TMP117 + NTC. Phase 1 (t282u) now routes power on the Rev C IN/OUT pairs; the six data-ring pogos are data only. The earlier data-ring assignment (pogo 1, 2 = +12 V; 3, 4 = GND; 5 = 12 V sense; 6 = spare / AGND sense) is superseded for Phase 1. None of that Phase 1 routing is adopted here as a locked Phase 0 electrical table. Optional TMP117 (I2C 0x48) and INA219 (I2C 0x40), and the NTC on A0, are already described in `firmware/pulse_driver.cpp` and [`docs/FIRST_ARTICLE.md`](FIRST_ARTICLE.md).

### Four proposed power pins (Rev C)

Pending formal approval ([`docs/dittobot_power_addendum_v3.txt`](dittobot_power_addendum_v3.txt)): a power-in pair and a power-out pair, 1.0 mm pins at 2.5 mm pitch, pair centers r = 8.60 mm at 30° and 210°. **Polarity (DECIDED 2026-11-28 by Craig Ralls, official):** IN-A / OUT-A = +12 V; IN-B / OUT-B = GND; OUT-A mates the partner's IN-A. Firmware support is compiled only with `-DDITTOBOT_REV_C_POWER` (default off): GPIO 27 (A1) sense through an assumed divider, GPIO 28 (A2) load-switch enable. GPIO 29 (A3) is the Plus battery-voltage ADC only, not a spare. The 12 V / 1.25 A bus must not go directly into a 3.3 V GPIO. The divider, load switch, and related hardware are assumed / not specified in the repo. A proposed per-module 12 V / cell path is in [`BOARD_REVISION_SPEC.md`](BOARD_REVISION_SPEC.md) §6.

### Soft-dock and hard-lock electrical behavior (quoted only)

Nothing new is added here.

- Mechanical gates remain as in [Success tests (locked)](#success-tests-locked): soft-dock ≥ 90 % at ≤ 2.5 mm / ±7°; hard-lock ≥ 95 % with all three pins seated.
- Firmware face states (`firmware/pulse_driver.cpp`, `face_update`): `FACE_IDLE` → `FACE_SOFT_DOCK` when any of the six data contacts is seated; `FACE_SOFT_DOCK` → `FACE_HARD_LOCK` when the contact mask is `0x3F` (all six); `FACE_HARD_LOCK` → `FACE_POWERED` (the source comment still says the 3-pin latch engages here on Phase 0, then "Presence probe on pogo 5, then power-up"; that pogo-5 wording is a firmware comment, not edited in this pass, and the sense home is flagged in PHASE1 §4.1); `FACE_POWERED` → `FACE_IDLE` when all six data contacts read open. `FACE_ERROR` is entered on any error flag.
- [`docs/dittobot/TEST_RIG.md`](dittobot/TEST_RIG.md): 12 V is applied to the contact bus for the soak **only after lock**.
- With `-DDITTOBOT_REV_C_POWER`, power-out is enabled only while `face_state == FACE_POWERED` unless that interlock is overridden at build time.

### Power architecture

Detailed options and inheritance live in [`docs/dittobot/POWER_ARCHITECTURE.md`](dittobot/POWER_ARCHITECTURE.md). This subsection does not replace that paper.

---

## Fab package

- `cad/voxel_cell_phase0_20mm.scad` (the real SCAD — blind Ø8.2 × 4.0 mm pocket, Option A sliding-pin release, 3-pin latch, 20 mm envelope)
- `cad/DittoBot_Phase0_FacePlate_20mm.svg` (top-view fab drawing, generated 2026-11-23 from the 20 mm redesign)
- `cad/DittoBot_Phase0_FacePlate_Dimensions.txt` (dimension table tracking locked spec numbers)
- `Phase0_Independent_Fab_Package/` (v0.2, 2026-09-08) was never committed to this repository (full history search; no such path). Face SOP/BOM/sims in-tree are the CAD and estimate script listed above. This file does not fabricate the missing package.
- DittoBot_Phase0_Aluminum_FacePlate_Package_v0.1.txt — aluminum plate package (offline package, not in this repo)
- `tools/phase0_estimate.py` — public estimate script (Maxwell-style force paper + basic I²R thermal), updated 2026-11-21 to current Ø6 mm NdFeB numbers; labeled estimate only

---

## Success tests (locked)

These seven locked success-test IDs are the LOCKS "Phase 0 test 1–7" set. They are **not** the same numbering as the Monte Carlo / `DB-P0-FACE-TP-001` gates **T1–T5** (also written **P0-T1…P0-T5** in [PHASE1.md §6.1](PHASE1.md#61-inherited-gates-unchanged) and [TEST_RIG.md](dittobot/TEST_RIG.md)). Cross-walk: success test 2 = T1 / P0-T1 soft-dock; 3 = T2 / P0-T2 hard-lock; 4 = T3 / P0-T3 shear; 6 = T4 / P0-T4 thermal soak; 7 = T5 / P0-T5 cycles. Success tests 1 (snap) and 5 (release) have no T1–T5 ID. Proposed Rev C checks are **T8–T11** only (addendum v3). Phase 1 two-module tests are **P1-T***. Always qualify a bare "T3" or "T5". None of the locked bars below are changed by this note.

1. **Snap** — 34.6 N axial at 0.5 mm gap on mild steel; off-axis and 60 °C still holds.
2. **Soft-dock** — ≥ 90 % capture at ≤ 2.5 mm lateral, ±7° angular; insertion ≤ 5 N.
3. **Hard-lock** — ≥ 95 % with all three pins seated.
4. **Shear** — ≥ 40 N through pins without plate yield. Simulated 5 028 N on the earlier 2-pin build, not a 3-pin measurement.
5. **Release** — magnet-pull retention ≥ 1.8 N via Option A sliding pin.
6. **Thermal** — 1.25 A through the contact bus ≥ 10 min. Log plate temp. 41 °C skin cap.
7. **Cycles** — 2 000 dock / undock on pins + sliding pin + contacts.

---

## Recommended checks (before full stack-up)

**Intentional relief (design-side insurance)**
- Sliding-pin bore: Ø2.0 mm nominal; verify roundness and finish before assembly.
- Pin bores: drill 0.05 mm oversize with the option to ream to final fit. A slightly loose pin that you bond in place beats a hole you can't clean up.
- Magnet pocket: locked Ø8.2 × 4.0 mm, blind (back intact as heat spreader), as in the geometry section and `cad/voxel_cell_phase0_20mm.scad`. Verify that depth with a depth micrometer through the opening before pressing. The 0.75 mm blind depth was the retired 30 mm face pocket (Ø6.10 × 0.75; see `retired/DittoBot_Phase0_FacePlate_Dimensions.txt`), not a current-article dimension and not a remaining floor thickness.

**Metrology sequence (article one)**
1. **Pin-bore true position** — CMM if available; otherwise a dowel pin of bore diameter plus a digital caliper. Catch a 0.5 mm offset before assembly.
2. **Blind pocket depth** — depth micrometer through the magnet opening, before any press. Log the number.
3. **Plate flatness** — surface plate and indicator, ≤ 0.10 mm target (loosened from 0.05 mm on 2026-11-21 after Monte Carlo showed 37.5% failure rate at 0.05 on 1 mm plate). A warped plate still kills soft-dock capture, but 0.10 is what a real shop can hit.
4. **Contact wipe** — 0.30–0.50 mm of travel on each pogo pair. Too little and you get intermittent; too much and you bend pins.
5. **Sliding-pin fit** — verify smooth travel and retention ≥ 1.8 N on a coupon before installing in the article.

**Why it matters:** simulation assumes perfect geometry. Real parts have burrs, epoxy creeps, and fab houses drill off-center. The relief and metrology close the cheapest failure modes before they cost you a plate.

---

## What is not in this file

- 25 mm cube envelope, Ø8.2 pocket, NdFeB disc Ø6.0×2–3 mm residual (coil release-only), DRV8871, axial pin, potting
- Retired 20 mm 4×EPM face (superseded 2026-11-21)
- Dual-cam face (superseded 2026-11-23b — `docs/GATE5_SUPERSEDED.md`)
- Community Enhancement Suites (optional skins, sensors, credit hooks — zero impact on these criteria)
- Native STEP/IGES, KiCad PCB, FEMM project (honest gaps)
- Companion / V2.0 language
