# Discrepancies

Resolved items record an author decision. Open items still need one.

## 1. CAD vs dimension table (Phase 0 20 mm face) — RESOLVED (2026-11-28, Craig)

CAD (`cad/voxel_cell_phase0_20mm.scad`) is the source of truth for chamfer, side ridges, and capture lateral. The old dimension-table / `docs/PHASE0.md` values are retired.

| Item | Authoritative (CAD) | Retired (old table / PHASE0) |
| :--- | :--- | :--- |
| Chamfer | 1.00 mm (`chamfer = 1.00`) | 0.50 mm |
| Side ridges | 1.00 mm high × 1.00 mm wide (`ridge_h = 1.00`, `ridge_w = 1.00`) | 0.50 high × 0.60 wide |
| Capture lateral | ±2.00 mm (SCAD header; no SCAD variable) | ±2.50 mm |

The dimension table, `docs/PHASE0.md` (Geometry, Capture), the faceplate SVG labels, and the `docs/PUBLIC_ARTICLE.md` Capture row were updated to the CAD values. Contact ring and latch-pin positions were already reconciled in commit `bcb8117`.

`sims/phase0_monte_carlo.py` already uses ridge 1.0 × 1.0 and chamfer 1.0 (comment: "CAD ridge widened 0.60→1.0 mm wide, 0.50→1.0 mm high; chamfer 0.50→1.0 mm"). That sim was not edited.

## 2. Pulse bank range: 30–48 V vs 36–48 V

`docs/PHASE1.md` §4.2 (table, "Pulse bank (30–48 V) | Never on any face contact") uses **30–48 V**. This file's value is not changed here.

Elsewhere the pulse bank is **36–48 V**, or 36 V nominal:

- `docs/DESIGN.md`: "DRV8871, 12 V. XIAO RP2040, 3.3 V. 36–48 V pulse bank."
- `docs/BUILD.md`: "Pulse bank: 36–48 V polypropylene film capacitors."
- `docs/BASELINE_UPGRADES.md`: "Pulse bank: 36–48 V polypropylene film capacitors"
- `docs/MIN_PARTS.md`: "PP film caps, 36–48 V, 100 V rating"
- `docs/MEASUREMENT_CARD.md` (25 mm card): "Pulse bank V | | 36–48 V |"
- `docs/LOCKS.md`: "36 V nominal pulse bank into DRV8871 (stay under 45 V abs)"
- `docs/dittobot/POWER_ARCHITECTURE.md`: "The pulse bank is **36–48 V**"

This predates the Rev C work. It needs author review. No value is changed in this pass.
