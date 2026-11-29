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

## 3. Release-retention definition vs power-pin spring force — OPEN (pending Craig)

The four proposed power pins' catalog mid-stroke force is about 2.35 N (4 × 60 gf, comparable Mill-Max 0914, spring #77). That figure **exceeds** the locked ≥ 1.8 N release-retention bar if the two are treated as a simple opposing sum (2.35 N > 1.8 N). A note that 2.35 N is "below" 1.8 N is incorrect.

Retention needs the same peak-versus-sum clarification as insertion force, and a direction clarification: insertion is a compressive peak during mating; retention is a hold / pull-apart bar. Whether the power-pin springs count against the 1.8 N bar, and on which stroke, is not decided here. The locked ≥ 1.8 N figure is unchanged, pending Craig's decision.
