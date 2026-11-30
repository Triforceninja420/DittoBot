# Pleasure Mode — Profile Schema

Design owner: Craig.  
Date: 2026-11-29.  
Version: v0.1  
Status: **paper schema**. Defines the contract the example JSON follows. No implementation exists.

Formal field list for pleasure-mode profiles stored in the control app. Matches [examples/pleasure-profile.json](../examples/pleasure-profile.json). All fields are optional at the schema level except where noted; missing fields fall back to defaults listed in [pleasure-mode.md](pleasure-mode.md).

## Top-level object

| Field | Type | Required | Default | Notes |
| :-- | :-- | :-- | :-- | :-- |
| profile_id | string | yes | — | Unique ID, e.g. `pleasure_mode_v0_1` |
| name | string | yes | — | Human-readable label |
| type | string | yes | `pleasure` | Must be `pleasure` |
| base_mode | string | yes | `soft_companion` | Inheritance path; must resolve to an existing mode doc |
| wearable | boolean | no | true | Full-body or partial shell vs free-standing |
| force_limit_n | number | yes | 35 | Must be ≤ 35 (the locked interrupt). App blocks higher. |
| soft_skin_required | boolean | yes | true | Must be true. App refuses profiles with false. |
| thermal_bias_c | number | no | 0 | Offset inside the existing thermal governor envelope |
| patterns | array of pattern objects | no | [] | Ordered playback library |
| partner_profile | object | no | null | Geometry/texture/feature config |
| local_learning | boolean | no | false | Local-only preference log |
| export_allowed | boolean | no | false | Whether the profile may leave the device |

## Pattern object

| Field | Type | Required | Notes |
| :-- | :-- | :-- | :-- |
| id | string | yes | Unique within the profile |
| type | string | yes | One of `pulse_train`, `sequential_faces`, `grip_release` |
| cycle_s | number | for pulse_train | Period in seconds |
| amplitude | number | for pulse_train | 0–1 fraction of the force cap |
| repeat | boolean | for pulse_train | Loop flag |
| speed_faces_per_s | number | for sequential_faces | Wave travel speed |
| direction | string | for sequential_faces | `proximal_to_distal` or `distal_to_proximal` |
| peak_force_fraction | number | for grip_release | 0–1 fraction of the force cap |
| hold_s | number | for grip_release | Peak hold duration |
| release_s | number | for grip_release | Release duration |

## Partner profile object

| Field | Type | Required | Notes |
| :-- | :-- | :-- | :-- |
| class | string | yes | `human`, `stylized`, or `furry` |
| texture | string | no | e.g. `short_fur`, `smooth`, `ridged`, `scaled` |
| features | array of strings | no | Volumetric stubs: `muzzle_stub`, `ear_volumes`, `tail_loop`, `paw_edge_rounding` |
| ridge_spacing_mm | number | no | Surface ridge period |
| tightness_curve | string | no | `gradual` or `steep` |
| notes | string | no | Free text |

## Validation rules (app-side, before any lattice command)

1. `force_limit_n` ≤ 35. Reject otherwise.
2. `soft_skin_required` === true. Reject otherwise.
3. Every pattern `amplitude` and `peak_force_fraction` is in [0, 1].
4. `base_mode` resolves to an existing mode document in the repo.
5. `partner_profile.class` is one of the three allowed values.
6. No field may retune the locked 25 mm cell core, pocket, pin, or DRV8871 parameters.

## What this schema does not do

- Does not define firmware commands. The app translates validated fields into existing pulse/thermal/state-machine calls.
- Does not add hardware. Texture and feature fields are configuration data only.
- Does not claim any measured behavior. All fields are paper until the measurement card is filled.

Paper until measured. Credit follows data.
