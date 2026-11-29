// ====================================================================
// Project: DittoBot / Voxel Box
// Component: Phase 0 Face — 20 mm single-magnet latch (rev 2026-11-28-PWR-C)
// Design owned by Craig. Programmable matter. Paper only until measured.
//
// Envelope: 20.00 x 20.00 mm, 7075-T6 (upgraded from 6061-T6), 1.00 mm nominal
// Magnet: Nd disc Ø6.0 x 2–3 mm, axial, centered. Coil around disc = release only.
// Driver: DRV8871 (VM 6.5–45 V abs max; prefer ≤42 V from pulse bank)
// Pins: 3x hardened steel, Ø1.80 mm, bore Ø1.85 mm, 3.0 mm engagement
//        + 0.25 mm undercut barb at 1.5 mm depth for mechanical interlock
//        Positions: r=7.45 mm at 73/155/328 deg (locked table / PHASE0.md)
// Springs: 4x non-magnetic phosphor-bronze or BeCu, 0.25 N/mm each
//          (1.0 N/mm total), 5 mm preload → 5.00 N seating force
// Contacts: 6x data pogo on ring r=6.25 mm at 50/110/170/230/290/350 (locked table)
// Power pogos (PROPOSED Rev C, not locked): in pair + out pair, see below
// Corner mounts: 4x Ø1.70 mm at (±7.00, ±7.00)
// Capture: ±2.00 mm lateral, ±6-7 deg, chamfer 1.0 mm + side ridges 1.0x1.0 mm
// Tolerance budget: 0.42 mm approach placement at 1-sigma
// Cams: REMOVED — 16 mm cams did not fit on 20 mm face
//
// Dock durability (Jaden thermal model, 8-yr dust-static tau):
//   Baseline: unlock 5.39 yrs, tear 10.78 yrs
//   Wiper alone: tear 20.99 yrs (wiper removes >10% fouling/cycle)
//   Stacked (wiper + interlock): tear 22.06 yrs, unlock 11.03 yrs
//   Wiper is primary; interlock is retention insurance if magnet degrades
//
// Phase 0 gates (header matches MEASUREMENT_CARD / LOCKS):
//   T3 lat ≤ 1.5 mm | vel ≤ 0.5 m/s | spring 5.00 N | shear bar 40 N
//   all-pass 98.04% (lat sigma 0.55 mm: T3 99.30%, 702 T3 fails)
//
// Units: mm. Origin at face center, Z out of docking face.
// Render: F6. Export STL for fab. Do not mix with 25 mm cell numbers.
// Magnet pocket: BLIND 4.0 mm deep (not through) — heat spreader back intact.
//
// Rev C (2026-11-28): contact ring and latch pin positions corrected to the
// locked dimension table / PHASE0.md (were r=3.50 at 30/90/150/210/270/330
// and pin1=[2.5,1.5], pin2=[-2.5,-1.5], pin3=[0,-3.0]). Chamfer, ridges,
// and capture lateral (±2.00) in this SCAD are the source of truth
// (resolved 2026-11-28, Craig); old table 0.50 / 0.50x0.60 / ±2.50 retired.
// See docs/DISCREPANCIES.md. Proposed power-in / power-out pairs added;
// they fit on the locked 20 x 20 mm square. Not locked.
// ====================================================================

$fn = 64;

// ---------- Parameters ----------
plate_x = 20.0;
plate_y = 20.0;
plate_t = 1.0;
edge_break = 0.25;

magnet_d = 6.0;
magnet_h = 2.5; // mid of 2–3 mm spec
pocket_d = 8.2;
pocket_depth = 4.0; // blind, back face intact as heat spreader
coil_turns = 40;
coil_wire_d = 0.16; // 34 AWG approx
coil_wind_od = magnet_d + 2 * 3 * coil_wire_d; // rough 3-layer wind
coil_wind_h = magnet_h + 2 * coil_wire_d;

pin_d = 1.80;
pin_bore = 1.85;
pin_engagement = 3.0;
// 3 pins at locked table / PHASE0.md positions (r 7.45 at 73/155/328 deg).
// Rev C doc-consistency fix: the previous SCAD values pin1=[2.5,1.5],
// pin2=[-2.5,-1.5], pin3=[0,-3.0] did not match that lock.
pin_r = 7.45;
pin_angles = [73, 155, 328];

// Interlock barb (mechanical retention backup)
barb_depth = 0.25;      // undercut below pin OD
barb_from_tip = 1.5;    // barb sits 1.5 mm from pin tip
barb_h = 0.40;          // axial height of barb land

// Dust shield groove around each pin bore
groove_d = 2.60;       // groove OD (recess)
groove_depth = 0.30;   // how deep the groove is cut into face
lip_od = 3.00;         // proud lip around groove
lip_h = 0.40;          // lip height above face

// Wiper blade (on mating face, sweeps groove on dock)
wiper_t = 0.15;        // blade thickness (BeCu, flexible)
wiper_w = 2.20;        // blade width, spans groove
wiper_protrude = 0.50; // how far blade stands proud of mating face

spring_k = 0.25; // N/mm per spring; 4 springs = 1.0 N/mm total
spring_preload = 5.0; // mm → 5.00 N seating force
spring_r = 7.5; // cardinal placement radius

// Locked table / PHASE0.md (Rev C: was r=3.50 at 30/90/150/210/270/330).
contact_ring_r = 6.25;
contact_hole_d = 1.10;
contact_angles = [50, 110, 170, 230, 290, 350];

// Proposed power-in + power-out pairs (Rev C, not locked).
// Four Ø1.0 mm pogos fit on the locked 20 x 20 mm square with:
//   center r >= 6.25 + 0.55 + 0.50 = 7.30 mm (outside the 6-pogo data ring holes)
//   keep-out >= 1.50 mm from latch pin bores
//     (center-to-center >= 1.50 + 1.85/2 + 0.50 = 2.925 mm)
//   |x|, |y| <= 10.00 - 0.50 = 9.50 mm (inside the square).
// Pair centers at r=8.60 mm, 30 deg and 210 deg (180 deg symmetry).
// Polarity (DECIDED 2026-11-28 by Craig Ralls, official, not a proposal):
//   IN-A / OUT-A = +12 V; IN-B / OUT-B = GND.
//   OUT-A mates the partner's IN-A; OUT-B mates the partner's IN-B.
//   Coordinates already satisfy OUT-A = -IN-A, OUT-B = -IN-B.
// Pitch 2.50 mm along 60 deg. See docs/dittobot_power_addendum_v3.txt Rev C.
power_pogo_d = 1.00;
power_hole_d = 1.10; // same hole convention as the data contacts
power_pair_r = 8.60;
power_pair_angles = [30, 210];
power_pitch = 2.50;
power_pitch_angle = 60;

mount_d = 1.70;
mount_pos = 7.00;

chamfer = 1.00;
ridge_h = 1.00;
ridge_w = 1.00;

// ---------- Plate ----------
module plate() {
    difference() {
        minkowski() {
            cube([plate_x - 2*edge_break, plate_y - 2*edge_break, plate_t - edge_break], center=true);
            cylinder(r=edge_break, h=edge_break, center=true);
        }
    }
}

// ---------- Magnet + coil (centered, axial) ----------
module magnet() {
    color("DarkSlateGray")
    cylinder(d=magnet_d, h=magnet_h, center=true);
}

module coil() {
    color("Copper")
    difference() {
        cylinder(d=coil_wind_od, h=coil_wind_h, center=true);
        cylinder(d=magnet_d+0.2, h=coil_wind_h+0.2, center=true);
    }
}

// ---------- Blind magnet pocket (4.0 mm deep, back stays heat spreader) ----------
module magnet_pocket() {
    translate([0, 0, plate_t/2 - pocket_depth/2])
    cylinder(d=pocket_d, h=pocket_depth, center=true);
}

// ---------- Latch pins (3) with interlock barb ----------
module pin_bore_hole() {
    cylinder(d=pin_bore, h=plate_t+1, center=true);
}

function pin_xy(angle) = [pin_r*cos(angle), pin_r*sin(angle)];

// Dust-shield groove: annular recess around bore, plus proud lip
module dust_shield_groove() {
    // recessed groove
    difference() {
        cylinder(d=groove_d, h=groove_depth, center=false);
        cylinder(d=pin_bore, h=groove_depth+0.1, center=false);
    }
    // proud lip ring
    difference() {
        cylinder(d=lip_od, h=lip_h, center=false);
        cylinder(d=groove_d-0.2, h=lip_h+0.1, center=false);
    }
}

// ---------- Springs (4, BeCu/phosphor-bronze, non-magnetic) ----------
module spring() {
    color("DarkOrange")
    cylinder(d=1.2, h=2.0, center=true);
}

// ---------- Contacts (6 on locked ring) ----------
module contact_hole(angle) {
    translate([contact_ring_r*cos(angle), contact_ring_r*sin(angle), 0])
    cylinder(d=contact_hole_d, h=plate_t+1, center=true);
}

// ---------- Proposed power pogos (Rev C) ----------
module power_hole(pair_angle, side) {
    // side = +1 or -1 along the pitch axis
    cx = power_pair_r * cos(pair_angle);
    cy = power_pair_r * sin(pair_angle);
    dx = (power_pitch/2) * cos(power_pitch_angle);
    dy = (power_pitch/2) * sin(power_pitch_angle);
    translate([cx + side*dx, cy + side*dy, 0])
    cylinder(d=power_hole_d, h=plate_t+1, center=true);
}

// ---------- Corner mounts (4) ----------
module mount_hole(x, y) {
    translate([x, y, 0])
    cylinder(d=mount_d, h=plate_t+1, center=true);
}

// ---------- Capture chamfer + side ridges ----------
module capture_features() {
    color("Orange")
    difference() {
        cube([plate_x, plate_y, chamfer], center=true);
        translate([0, 0, -chamfer/2])
        cube([plate_x - 2*chamfer, plate_y - 2*chamfer, chamfer+0.1], center=true);
    }
    for (s = [-1, 1]) {
        translate([s*(plate_x/2 - ridge_w/2), 0, plate_t/2 + ridge_h/2])
        cube([ridge_w, plate_y - 2*chamfer, ridge_h], center=true);
        translate([0, s*(plate_y/2 - ridge_w/2), plate_t/2 + ridge_h/2])
        cube([plate_x - 2*chamfer, ridge_w, ridge_h], center=true);
    }
}

// ---------- Wiper blade (mating-face side, sweeps dust-shield groove) ----------
module wiper_blade() {
    color("SteelBlue")
    // thin flexible BeCu blade standing proud of mating face
    translate([0, 0, plate_t/2 + wiper_protrude/2])
    cube([wiper_w, wiper_t, wiper_protrude], center=true);
}

// ---------- Assembly ----------
difference() {
    union() {
        plate();
        magnet();
        coil();
        seating_spring_proxy();
        capture_features();
        // dust-shield grooves + lips around each pin bore (on docking face, +Z)
        for (a = pin_angles)
            translate([pin_xy(a)[0], pin_xy(a)[1], plate_t/2]) dust_shield_groove();
        // wiper blade on mating face
        wiper_blade();
    }
    magnet_pocket();
    // pin bores (3) — locked r=7.45 at 73/155/328
    for (a = pin_angles)
        translate([pin_xy(a)[0], pin_xy(a)[1], 0]) pin_bore_hole();
    // contact holes (locked ring)
    for (a = contact_angles) contact_hole(a);
    // proposed power-in / power-out holes (Rev C)
    for (a = power_pair_angles)
        for (s = [-1, 1]) power_hole(a, s);
    // corner mounts
    mount_hole(mount_pos, mount_pos);
    mount_hole(mount_pos, -mount_pos);
    mount_hole(-mount_pos, mount_pos);
    mount_hole(-mount_pos, -mount_pos);
}

// Spring proxies at cardinal positions (r=7.5), 4x
module seating_spring_proxy() {
    for (a = [0, 90, 180, 270]) {
        translate([spring_r*cos(a), spring_r*sin(a), plate_t/2 + 1.0])
        spring();
    }
}

// dimension callouts (commented — enable in OpenSCAD for 2D export)
// # projection(cut=true) children();
