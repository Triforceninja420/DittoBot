# Safety Hardening — Spec

Design owner: Craig.  
Date: 2026-11-29.  
Version: v0.1  
Status: **paper spec**. No firmware, hardware, or measurement exists for these layers. Inherits the locked 25 mm cell and all existing safety locks (35 N interrupt, soft safety skin, thermal governor, e-stop, mic-mute).

Theme: **defense in depth**. Every safety layer assumes the layer above it is lying. The app can be buggy, compromised, or malicious — the cell must still refuse to hurt anyone.

## 1. Firmware-level force and thermal caps

The 35 N human-contact interrupt and the thermal governor (41 °C / 36 °C envelope) are enforced in the cell's own firmware, not in the control app. The app sends intent; the firmware decides whether the pulse bank fires.

- Force sensing (or a conservative proxy such as coil current and pulse width) runs on the XIAO RP2040 Plus inside each cell.
- Any command that would produce contact force above 35 N is dropped before the DRV8871 gate. The cell reports a blocked-command event up the mesh.
- Thermal: pulse width and duty cycle are clamped by the governor in firmware. The app's thermal_bias_c field can only reduce the envelope, never expand it.
- No firmware build flag, app message, or profile field may raise these caps. They are compile-time constants in a locked header.

## 2. Dual-channel interrupt

Two independent sensing paths must both agree before motion continues on any human-proximate face.

- **Channel A**: primary force/current sense on the pulse path.
- **Channel B**: independent secondary sense — e.g., a separate current-sense amplifier on a different ADC channel, or a mechanical micro-switch in the soft skin that opens on compression beyond a threshold.
- Motion is allowed only when both channels read safe. A disagreement between channels trips a fault state: pulse bank off, cell reports fault, leader isolates the cell from the mesh.
- Disagreement is sticky until a power cycle or an explicit leader-side reset. A single transient blip does not clear it.

This means a single failed sensor cannot silently disable safety, and a single stuck-safe sensor cannot brick the cell either — the fault is visible and recoverable.

## 3. Watchdog

If the leader cell (or the control app bridge) stops sending heartbeat messages, the mesh powers down the pulse bank.

- Heartbeat interval: 1 Hz (configurable downward, never upward past 1 Hz in the locked header).
- Missed heartbeats: 3 consecutive misses → pulse bank off on every cell. 10 consecutive misses → full inward-compaction to brick on every cell that supports it, or safe-power-down on cells that don't.
- The watchdog runs on the cell's own clock, independent of the app. It cannot be disabled by any app command.
- Recovery requires a fresh heartbeat stream from an authenticated leader.

## 4. Rate limiting

No pattern or pulse sequence may fire faster than the hardware's rated cycle life.

- Per-face cycle counter in firmware, non-volatile where possible (or reconstructed from session logs).
- A pattern whose requested frequency would exceed the rated cycle life for the soft-skin faces is throttled to the max safe rate and the app is told.
- Aggregate mesh-wide pulse rate is capped so the shared 12 V bus and 1.5 A eFuse are never asked for more than they are rated for across all cells simultaneously.
- Rate-limit events are logged and reported; they are not silent.

## 5. Session timeout

After inactivity, the lattice powers down.

- Inactivity = no app command or heartbeat for 15 minutes (default; configurable downward).
- On timeout: pulse bank off, then inward-compaction to brick (or safe-power-down).
- Re-arming requires explicit user action in the app — not just a reconnect.
- This protects against a forgotten session, a dead phone, or an abandoned wearable shell.

## 6. Physical kill switch

A hardware switch wired directly across the pulse-bank supply, not software-mediated.

- Location: on the leader cell or on the power brick, reachable without disassembly.
- Function: cuts 12 V to the DRV8871 bank instantly. Bypasses firmware, app, mesh, and interrupts entirely.
- It is the one control that is allowed to be absolute: no dual-channel agreement, no heartbeat, no session. Flip it and everything stops.
- Labeled and colored so it is identifiable by touch in low light.
- No firmware may read its state to "re-enable" anything; the switch is one-way until manually reset.

## 7. Layer interaction summary

| Layer | Where it lives | What it blocks | What it cannot be overridden by |
| :-- | :-- | :-- | :-- |
| 35 N interrupt | Cell firmware | Excessive contact force | App, profile, any command |
| Thermal governor | Cell firmware | Over-temp pulses | App thermal bias (reduce only) |
| Dual-channel | Cell firmware + sensor | Motion on disagreement | Single sensor failure |
| Watchdog | Cell firmware clock | Pulse bank on heartbeat loss | App silence |
| Rate limiter | Cell firmware | Cycle-life overrun | Pattern frequency requests |
| Session timeout | Cell firmware | Abandoned sessions | Forgotten app |
| Physical kill switch | Hardware bus | Everything | Nothing |

Each layer fails safe. The kill switch is the floor; everything above it is additional.

## 8. What this spec does not do

- Does not change the locked 25 mm cell core, pocket, pin, or DRV8871 parameters.
- Does not add new Phase 0 or Phase 1 test IDs. Any future implementation gets its own measurement cards.
- Does not claim certification. These are design targets for a future firmware revision.
- Does not apply to Phase 0 20 mm face articles; it targets the 25 mm baseline and later.

## 9. Implementation order (when firmware work resumes)

1. Firmware-level force and thermal caps (smallest diff, biggest safety gain).
2. Watchdog heartbeat.
3. Session timeout.
4. Rate limiter.
5. Dual-channel interrupt (needs the secondary sensor path designed).
6. Physical kill switch (needs a Rev C or later board revision with the switch wired in).

Paper until measured. Credit follows data. Inherits: DESIGN.md, PAPER_STATUS.md, LOCKS.md, specs/pleasure-mode.md.
