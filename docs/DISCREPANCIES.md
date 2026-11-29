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

## 3. Release-retention definition vs power-pin spring force — OPEN (pending measurement; 1.8 N unchanged)

The four proposed power pins' catalog mid-stroke force is about 2.35 N (4 × 60 gf, comparable Mill-Max 0914, spring #77). That figure **exceeds** the locked ≥ 1.8 N release-retention bar if the two are treated as a simple opposing sum (2.35 N > 1.8 N). A note that 2.35 N is "below" 1.8 N is incorrect.

Direction, made explicit: a compressed pogo spring pushes the faces apart and so opposes axial hold. A simple model is `net hold = available axial hold − pogo push-apart`. The locked 1.8 N figure is the **required net**, not a measured available hold. Available hold at working stroke is **TBD** (the 34.6 N snap bar is a different test). The 5.00 N seating-spring direction in this equation is **undefined**. Under that model, #77 pins would need available hold ≥ 4.15 N to clear the bar. Full arithmetic is in [`BENCH_TARGET_SPEC.md`](BENCH_TARGET_SPEC.md) §1.

The locked **≥ 1.8 N** figure is not raised. The proposal in this pass is the **lower-force spring path**: Mill-Max spring **#72 at 35 gf mid-stroke** (2021 catalog `023M-028M`, 2 A continuous) on a listed through-hole pin `0906-1-15-20-72-14-11-0` (~1.37 N for four). No #72 is listed for the 0914 body; do not invent one. The low-force announcement quotes #72 at **45 gf** on 0933/0992, which conflicts with the catalog's 35 gf; both are cited in the bench spec. Raising the 1.8 N bar remains an option for Craig, with the justification listed in the bench spec; the number is unchanged until that decision is recorded.

## 4. PHASE1 1.5 A eFuse trip vs Rev C 3.0 A polyfuse — OPEN (distinct elements; 1.5 A not retuned)

These are not the same protection element.

- **3.0 A auto-reset polyfuse**, "Backup", "upstream of the switch", "headroom above 1.25 A, per addendum v3": already aligned in `docs/PHASE1.md` §4.2 and in the PHASE0 citation (was 1.5 A in an earlier PHASE1 draft). This is the Rev C polyfuse.
- **Source current limit (A's load switch / eFuse): trip 1.5 A; response ≤ 1 ms (TBD by part)** in §4.2, and **F-OC** in §4.5: "A's eFuse trip > 1.5 A", cut this face's power ≤ 1 ms, retry, then latch off. PHASE1 § later says load switch / eFuse parts are still to be chosen (no PN). This is a **fast, electronic current limit on A's load switch**, a different role from a slow auto-reset polyfuse.

Because they are distinct, the 1.5 A trip was **not** changed to 3.0 A in this pass. Options, pending a design decision (not taken here):

1. Keep 1.5 A as the eFuse / F-OC trip (tight to the 1.25 A operating cap, leaves the 3.0 A polyfuse as backup headroom).
2. Raise the eFuse trip, with justification (coordination with the 3.0 A polyfuse, inrush 2.0 A / 10 ms hard ceiling in §4.3, and the comparable pin's current rating).
3. Confirm, if new evidence appears, that they were always meant to be the same part — only then would "align to 3.0 A (was 1.5 A)" apply to the trip / F-OC lines.

**Also flagged:** the 3.0 A polyfuse exceeds the comparable 0914 pin's **2 A continuous** rating (it equals that pin's **3 A peak** as printed in the 2021 catalog). Digi-Key prints 2 A for the same MPN; Mill-Max's product page prints 7 A / 5.6 A derated, which is not what Digi-Key prints. A 3.0 A backup device can pass more current than the comparable pin is catalogued to carry continuously. The polyfuse hold/trip curve is TBD. This is not a reason, by itself, to move the 1.5 A eFuse trip.

`T4_CURRENT_MU` 1.5 A in HARDWARE_MAPPING / the Phase 0 Monte Carlo is a bus-capability distribution (gate ≥ 1.25 A), not a fuse. The shear safety factor ≥ 1.5 is a different quantity. Neither was changed.

## 5. XIAO RP2040 GPIO 5 not pinned out, and GPIO 6/7 I2C clash — OPEN (board revision)

Documented in [`HARDWARE_MAPPING.md` §7](HARDWARE_MAPPING.md#7-open-hardware-issues-xiao-rp2040-gpio). A proposed options write-up (board swap vs five data lines, I2C mux, pin and power constraints, ordering checklist) is in [`BOARD_REVISION_SPEC.md`](BOARD_REVISION_SPEC.md). Sensors (TMP117, INA219) remain optional and default off. No firmware, lock, or face-geometry change in this pass.
