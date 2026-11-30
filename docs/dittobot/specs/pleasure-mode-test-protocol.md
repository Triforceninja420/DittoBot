# Pleasure Mode — Test Protocol Sketch

Design owner: Craig.  
Date: 2026-11-29.  
Status: **sketch only**. No pass bar set. No test IDs assigned. Not a measurement card.

Short list of the first measurements worth taking if a soft-face article for pleasure mode is ever built. This is a starting point for a future filled card, not a claim that any of it has been done.

## First measurements (proposed order)

1. **Max contact force on a soft-skin face** — verify the 35 N interrupt trips at or below the cap under worst-case grip-release peak. Inherited lock; confirm the mode layer cannot override it.
2. **Soft-skin integrity after N cycles** — run a representative pattern library (slow build + rolling wave + grip-release) for a stated cycle count and inspect for tears, delamination, or coating wear. N TBD.
3. **Temperature rise at the face** — log plate temp during sustained pattern playback; confirm it stays inside the existing 41 °C / 36 °C governor envelope with the thermal bias applied.
4. **Pattern repeatability** — fire the same stored pattern twice and compare face actuation timing and amplitude. Drift budget TBD.
5. **Profile switch time** — time from loading one partner profile to the lattice reporting the new geometry ready. Budget TBD.
6. **Inward-compaction recovery** — collapse a pleasure-mode assembly to brick and re-expand; check that soft-skin faces reseat without damage.

## What this is not

- Not a certification path. No medical, therapeutic, or safety claim is implied by running any of these.
- Not a Phase 0 or Phase 1 deliverable. Pleasure mode remains phase-unassigned.
- Not a substitute for the blank [pleasure-mode-measurement-card.md](pleasure-mode-measurement-card.md). When numbers exist, they go in the card; this sketch just says which numbers to look for first.

Paper until measured. Credit follows data.
