# Pleasure Mode — Paper Spec

Design owner: Craig.  
Date: 2026-11-29.  
Version: v0.2  
Status: **paper spec**  
Phase: unassigned (v5+ wearable inheritance). Repo defines only Phase 0 and Phase 1.  
Phase basis: Soft Companion / Clothing Mode, Flight Suit Mode, Massage mode, Partner mode.

Sparse-to-medium density lattice that forms a wearable or free-standing partner interface. Same locked 25 mm cell core. Mode-specific layers (internal geometry, surface motion, texture, temperature bias, pattern playback) sit on top of the soft-companion clothing path and the flight-suit wearable shell. Can collapse into a dense brick via the existing inward-compaction path.

## Partner profiles

Profiles are pure configuration data stored in the control app. They do not change the cell core, materials, or Phase 0 face.

| Profile class | What changes | What stays identical |
|---------------|--------------|----------------------|
| Human         | Size, depth, ridge spacing, tightness curve, temperature bias | Cell core, pin hard-lock, 35 N interrupt, soft safety skin |
| Stylized      | Exaggerated proportions, non-anatomical shapes, fantasy textures | Same |
| Furry / non-human | Surface texture class (short fur, scales, smooth hide, ridges), muzzle or ear volume stubs, paw/claw-safe edge rounding, tail-loop geometry | Same |

A furry profile is just a texture map + optional volumetric stubs. No new materials required. The lattice still uses the same faces and coatings.

## Surface behaviors (conceptual)

- **Pulse trains**: repeating low-force expansion/contraction cycles driven by the existing pulse path.  
- **Rolling waves**: sequential face actuation that travels along a limb or internal channel.  
- **Grip-and-release**: localized higher-density zones that tighten then relax under the 35 N cap.  
- **Texture playback**: pre-defined surface height maps (smooth, ridged, knotted, short-fur approximation) applied by differential face offset.  
- **Temperature bias**: small offset inside the existing thermal governor (no new heaters claimed).  
- **Pattern libraries**: stored sequences (slow build, edging hold, finish pulse, aftercare soft) that can be triggered or learned.

All behaviors remain inside the current pulse, thermal, and force envelopes until measured cards exist.

## Wearable vs free-standing

- **Wearable**: uses flight-suit geometry at soft-companion density. Full-body or partial (torso + limbs, or just lower body). Soft inner clearance mandatory.  
- **Free-standing**: denser structural zones form a stable base; softer zones form the partner interface. Can be left on a surface or held.  
- Both can reconfigure on the fly using the existing variable-density and inward-compaction paths.

## Control & learning

- Intent sources: control app, simple gesture, stored profile, or optional local preference log.  
- Preference log (local only): records which patterns, speeds, and profiles were used longest. No cloud requirement.  
- E-stop and force interrupt remain hard overrides.

## Safety (inherited, not new)

- 35 N human-contact interrupt stays active and is not overridden.  
- Soft safety skin mandatory on every human-proximate face.  
- No medical, therapeutic, or safety certification claimed.  
- Temperature, force, and duty cycle stay inside existing cell limits until cards are filled.  
- Mic-mute and E-stop paths from companion notes still apply.

## Test gates

TBD. No pleasure-mode test IDs exist. Future claims of “partner behavior” or “furry-compatible” wait on filled cards for force, temperature, cycle life, and soft-skin behavior.

## Assumptions

- Internal geometry, texture maps, and motion patterns are paper.  
- Furry profiles are configuration data only.  
- Continuous wear or free-standing use is conceptual until soft-companion and structural cards are filled.

## Parent

- MODES.md — Soft Companion / Clothing Mode  
- MODES.md — Flight Suit Mode (v5+)  
- COMPANION_TOOL_MODES.md — Massage mode, Partner mode  
- specs/soft-companion.md  
- specs/flight-suit.md  

Paper until measured. Credit follows data.
