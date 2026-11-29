# Open discrepancies (pending author decision)

This file lists conflicts the repo does not resolve. It does not pick a winner and it does not retune any locked value. Reconciliation is a follow-up pending an author decision.

## 1. CAD vs dimension table (Phase 0 20 mm face)

Contact ring and latch-pin positions were reconciled in commit `bcb8117` (SCAD updated to the locked table / `docs/PHASE0.md` values: ring r=6.25 at 50/110/170/230/290/350; latch r=7.45 at 73/155/328). The items below still disagree. The repo does not show which side is authoritative.

| Item | `cad/voxel_cell_phase0_20mm.scad` | `cad/DittoBot_Phase0_FacePlate_Dimensions.txt` |
| :--- | :--- | :--- |
| Chamfer | `chamfer = 1.00` | `Chamfer: 0.50` |
| Side ridges | `ridge_h = 1.00`, `ridge_w = 1.00` (header: "1.0x1.0 mm") | `Side ridges: 0.50 high x 0.60 wide` |
| Capture lateral | header comment: "Capture: ±2.00 mm lateral" (no SCAD variable) | `Lateral: +/- 2.50` |

`docs/PHASE0.md` (Geometry, Capture) matches the dimension table (chamfer 0.50 mm, ridges 0.50 high × 0.60 wide, lateral ±2.50 mm), not the SCAD values above. The SCAD capture/ridge numbers are also noted in `sims/phase0_monte_carlo.py` ("CAD ridge widened 0.60→1.0 mm wide, 0.50→1.0 mm high; chamfer 0.50→1.0 mm"). That note is not treated here as a lock or a decision.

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
