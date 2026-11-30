# Pure Exoskeleton / Strength Amplification Mode — Paper Spec

Design owner: Craig.
Date: 2026-11-29.
Version: v0.3
Status: **paper spec**
Phase: paper, not assigned a single phase gate. Numbered phases are defined in [PHASES.md](../PHASES.md): Phase 0 (one face), Phase 1 (two-module dock plus scheduled Marble), Phase 2 (four-module lattice demos), Phase 3 (60–200 module field trial), and Phase 4 (post-2040 / V2.0 territory). Phase 5+ is not defined yet. The parent still places this mode as a v5+ speculative inheritance roadmap; v5+ is a version-ladder label ([DESIGN.md](../../DESIGN.md) §3, current baseline is v4), not a defined phase. Suit-shell and exo load-path discussion is in [FLIGHT_SUIT_HARDWARE_DRAFT.md](FLIGHT_SUIT_HARDWARE_DRAFT.md) (draft for review, not a lock).
Phase basis: [MODES.md](../../MODES.md) status line (“speculative inheritance roadmap for v5+”) and [Pure Exoskeleton / Strength Amplification Mode](../../MODES.md#1-pure-exoskeleton--strength-amplification-mode-no-flight); inheritance rule at [Inheritance rule (all modes)](../../MODES.md#inheritance-rule-all-modes). The earlier claim that no Phase 2+ document exists is retired; see [PHASES.md](../PHASES.md).

Same wearable full-body shell as the flight suit, minus thruster faces. Focus is load sharing and force multiplication at joints for lifting, carrying, or sustained posture.

From the parent:

- Structure: denser cells at shoulders, elbows, hips, knees, and spine. Lighter panels on limbs and torso. Pin + detent carry external loads; soft inner layer stays.
- Power: stays on the baseline bus (no separate thruster path). Optional denser energy zone in the torso or lower back for longer duty cycles.
- Behavior: local mesh coordinates joint-level assistance. Can lock into rigid support postures or stay partially compliant. Optional soft safety skin remains active on human-proximate surfaces. See [soft-safety-skin.md](soft-safety-skin.md).
- Reconfiguration: can still compact into a dense brick for transport. No propulsion faces required.

The parent calls this a paper intermediate and a useful stepping stone before flight modules exist. Measured cards for structural cells are still the gate.

## Inheritance

Inherits the locked 25 mm cell core, unchanged ([DESIGN.md](../../DESIGN.md), [PAPER_STATUS.md](../../PAPER_STATUS.md)):

- 25 mm cube envelope
- Centered Ø8.2 × 4.0 mm pocket (locked)
- Nd disc Ø6.0 × 2–3 mm hold; coil around the disc, release-only (Alnico off this cell)
- DRV8871, 12 V, pulse-only
- Axial pin hard-lock
- Full cavity potting and face coatings
- XIAO RP2040 Plus, 3.3 V; 36–48 V pulse bank

This paper spec does not retune that core, change Phase 0 locks or CAD, or rewrite measurement cards. Mode-specific layers sit on top. Dock compatibility with earlier cells is preserved where the parent already says so.

## Test gates

TBD, no pass bar set. The parent names measured structural-cell cards as the gate. No exoskeleton-specific test IDs exist in the repo.

## Assumptions

- Joint-level force multiplication, assistance behavior, and optional denser energy zoning are paper inheritance, modeled, not measured.
- No strength-amplification ratio or load rating is stated in the parent, and none is added here.

## Parent

[MODES.md — Pure Exoskeleton / Strength Amplification Mode](../../MODES.md#1-pure-exoskeleton--strength-amplification-mode-no-flight).

Paper until measured. Credit follows data.
