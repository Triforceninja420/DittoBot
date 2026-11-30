# CONTROL_APP.md — Lattice control system

Design owner: Craig.  
Date: 2026-11-29.  
Status: outline. Not implemented. Compatible with the current 25 mm baseline.

A lightweight control app that talks to one leader cell (or a USB/serial bridge) and commands the lattice. Same core logic on mobile and PC so the interface stays consistent.

## Platforms
- **Mobile** (iOS / Android): primary field tool. Touch lattice builder, status at a glance, collapse button.
- **PC** (Windows / macOS / Linux): same UI in a window or browser. Better for larger assemblies and logging.

Both talk to the same protocol. A web version can serve both if preferred.

## Core features
- Visual lattice builder: place, move, and delete cells in a 3D or 2.5D grid. Push the resulting docking plan.
- Per-face status: soft-dock, hard-lock (pin seated), fault, temperature.
- Pulse and thermal controls: fire release pulse, view plate temp, enforce the governor.
- Collapse to brick: one button that runs the inward-compaction sequence already described in POST_2040_OUTLOOK.md.
- Power and mesh health: shared bus voltage, leader status, simple battery estimate if energy cells are present.
- Later hooks (do not build yet): thruster face enable, pressure-hull mode, rad-hard telemetry.

## Profile-based modes (pleasure mode)

Pleasure mode is loaded as a stored profile, not a separate app mode. The control app treats it like any other shape: load the profile JSON, the lattice reconfigures to the soft-companion density and flight-suit wearable geometry, and the mode-specific layers (internal volumes, surface motion, texture, temperature bias, pattern playback) activate on top.

- **Load profile**: import a JSON file matching the schema in [specs/pleasure-mode-profile-schema.md](dittobot/specs/pleasure-mode-profile-schema.md). The example lives at [examples/pleasure-profile.json](dittobot/examples/pleasure-profile.json).
- **Trigger patterns**: each pattern in the profile (pulse_train, sequential_faces, grip_release) can be fired manually, looped, or sequenced from the pattern library.
- **Hard overrides**: the 35 N human-contact interrupt and the thermal governor are not configurable from the app. Any command that would exceed them is blocked before it reaches the mesh. E-stop remains a hard cut.
- **Partner profile selection**: switching between human, stylized, and furry/non-human classes is a profile-data swap only. No new hardware path is exposed.

## Control flow
1. App connects to leader cell (BLE, Wi-Fi, or USB serial).
2. User builds or loads a shape (including a pleasure-mode profile).
3. App sends state-machine commands (Approach → Soft Dock → Verify → Hard Lock).
4. Cells report lock state and temperature back up the mesh.
5. App shows live status and blocks unsafe moves (low power, over-temp, incomplete lock, force-limit breach).

## What it does not do
- Does not replace the measurement card.
- Does not claim flight, deep-ocean, or suit mode until those faces exist.
- Does not change the locked pocket or pin geometry.
- Does not bypass safety interrupts for any mode, including pleasure mode.

## Implementation notes
- Start with a Python script or simple web UI that talks over serial to the existing pulse driver firmware.
- Mobile can wrap the same API later (React Native, Flutter, or a progressive web app).
- Keep the command set small and documented so any language can drive it.
- Profile JSON is validated against the schema before any lattice command is sent.

See BUILD.md, DESIGN.md, and firmware/pulse_driver.cpp for the current cell interface this app would drive. Pleasure-mode parents: [specs/pleasure-mode.md](dittobot/specs/pleasure-mode.md), [COMPANION_TOOL_MODES.md](dittobot/COMPANION_TOOL_MODES.md).

Paper until the first multi-cell demo exists.
