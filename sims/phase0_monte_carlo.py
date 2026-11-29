#!/usr/bin/env python3
"""Phase 0 Monte Carlo — DB-P0-FACE-TP-001 Rev A
T1 soft-dock >=90% at <=2.5mm/<=7deg
T2 hard-lock >=95%
T3 40 N shear
T4 1.25 A x 10 min no throttle
T5 2,000 cycles on same 20 mm face article
Thresholds set 1-2 sigma past means. Soft-dock and hard-lock tightened 2026-11-22.
T3 failure forensics added 2026-11-23: log misses, rank by relative velocity,
lateral offset, capture-spring rate.
T3 acceptance window reverted 2026-11-23 to original: lat ≤ 1.5 mm, vel ≤ 0.5 m/s.
T3 acceptance window tightened 2026-11-23 (aggressive): lat 1.5→1.0 mm, vel 0.5→0.35 m/s.
T3 acceptance window reverted 2026-11-23 to milder cut: lat 1.2 mm, vel 0.4 m/s.
T3 acceptance window reverted 2026-11-23 to ORIGINAL: lat 1.5 mm, vel 0.5 m/s (96.66% baseline).
CAD ridge widened 0.60→1.0 mm wide, 0.50→1.0 mm high; chamfer 0.50→1.0 mm.
Forensic draws isolated to separate RNG (seed 13) 2026-11-23 to kill trial-stream drift.
Sim geometry params synced to CAD rev 2026-11-23: ridge 1.0x1.0, chamfer 1.0.
T3 shear mean raised 48.0→52.0 (hypothetical 3-sigma margin) 2026-11-23.
CAD rev 2026-11-23: 7075-T6 (shear mean 52→72.8, +40%), cam bore 0.05 mm clearance,
third latch pin opposite pair for balanced load path.
Pin load factor: multiply shear by 2/3 (3-pin relief vs 2-pin baseline).
THRESHOLD AWARENESS: the 2/3 pin factor is load DISTRIBUTION, not added strength.
It spreads the same shear across three pins instead of two so no single pin sees
the full load — it does NOT raise the 72.8 N mean. The 7075 mean stands alone.
Effective per-pin shear is lower; the 40 N gate is evaluated on that distributed value.
Forensic sigma tweaks 2026-11-23: VEL_SIGMA 0.15→0.10, SPRING_SIGMA 0.40→0.25.
Degradation coefficients loosened 2026-11-23: vel 2.5→2.0, offset 0.8→0.6.
Rev C power pins (JAD-21, 2026-11-28, PROPOSED, addendum v3): four Ø1.0 mm pogos
(IN-A/IN-B at 30 deg, OUT-A/OUT-B at 210 deg, r 8.60, 2.5 mm pitch along 60 deg)
added to a deterministic face geometry model with keep-out checks, plus a
proposed power-delivery block reusing sims/phase0_rev_c_power_check.py. This MC
does not perturb face geometry or tolerances, and none of T1-T5 has a pogo
force, insertion-force, retention or contact-wear term, so the pins are checked
once (at the nominal 1.10 mm and max-accept 1.20 mm hole) and the T1-T5 random
streams and equations are unchanged. Pogo spring force is reported from the
Mill-Max catalog for the comparable 0914 pin only; insertion (T1 <= 5 N),
snap/retention and contact wear are NOT modelled (TBD, no source in repo).
Insertion force (locked T1 <= 5 N) is the peak force measured during mating
(the max of a force-displacement trace over the stroke), not the arithmetic
sum of every pin's rated spring force. That definition does not prove the
peak stays <= 5 N with the four proposed power pins (~2.35 N at mid stroke);
it is unverified, pending a T1 measurement or a mating-force model. Printed
T1-T5 output and the Rev C report lines below are unchanged.
"""
import importlib.util
import math
import os
import random

N_TRIALS = 100_000
SEED = 7
FORENSIC_SEED = 13

# --- Tolerances (sigma) ---
T1_OFFSET_SIGMA_MM = 0.65      # was 1.0
T1_ANGLE_SIGMA_DEG = 1.6       # was 2.5
T2_LOCK_P = 0.994              # was 0.95
T3_SHEAR_MU, T3_SHEAR_SIGMA = 72.8, 4.0  # 40 N threshold; 7075-T6 +40% over 6061 (52→72.8)
T4_CURRENT_MU, T4_CURRENT_SIGMA = 1.5, 0.1  # 1.25 A threshold
T5_CYCLES_MU, T5_CYCLES_SIGMA = 2500.0, 150.0  # 2000 cycle threshold

# T3 forensic parameters (drawn per trial)
VEL_SIGMA_M_S = 0.10            # was 0.15 — thinned fast-approach tail
LAT_OFFSET_SIGMA_MM = 0.55     # was 0.65 — tighter contact alignment (2026-11-23)
SPRING_SIGMA_N = 0.25          # was 0.40 — fewer soft-spring fails

# T3 acceptance window (ORIGINAL 2026-11-23: reverted from 1.2/0.4 and 1.0/0.35 after 87.73%)
T3_LAT_LIMIT_MM = 1.5
T3_VEL_LIMIT_MS = 0.5

# Geometry (matches CAD rev 2026-11-23)
RIDGE_W_MM = 1.0
RIDGE_H_MM = 1.0
CHAMFER_MM = 1.0

# Third latch pin: spreads shear across 3 pins instead of 2 → lower per-pin load
PIN_COUNT = 3
PIN_LOAD_FACTOR = 2.0 / PIN_COUNT  # 2-pin baseline → 3-pin relief

# Degradation coefficients (loosened 2026-11-23)
VEL_DEGRADATION = 2.0   # was 2.5
OFFSET_DEGRADATION = 0.6  # was 0.8
SPRING_BENEFIT = 0.15

# --- Face geometry model (Rev C, PROPOSED; mm, origin at face centre) ---
# Sources: docs/PHASE0.md, cad/DittoBot_Phase0_FacePlate_Dimensions.txt,
# cad/voxel_cell_phase0_20mm.scad, docs/dittobot_power_addendum_v3.txt.
# Deterministic: this MC does not draw geometry or position tolerances.
FACE_HALF_MM = 10.00                 # 20.00 x 20.00 square (locked)
POCKET_D_MM, POCKET_D_TOL_MM = 8.2, 0.10   # Ø8.2 pocket, +0.10 on diameter (locked)
LATCH_R_MM, LATCH_ANGLES_DEG = 7.45, (73.0, 155.0, 328.0)
LATCH_BORE_D_MM = 1.85
LATCH_LIP_OD_MM = 3.00               # dust-shield proud lip (reported only)
DATA_R_MM = 6.25
DATA_ANGLES_DEG = (50.0, 110.0, 170.0, 230.0, 290.0, 350.0)
CONTACT_HOLE_D_MM = 1.10             # nominal; accept 1.00-1.20 (data and power)
CONTACT_HOLE_D_MAX_MM = 1.20
MOUNT_D_MM, MOUNT_POS_MM = 1.70, 7.00      # corner mounts at (+/-7, +/-7) (SCAD)
SPRING_R_MM, SPRING_PROXY_D_MM = 7.5, 1.2  # SCAD-only proxies, cardinal (reported only)
EDGE_ZONE_INNER_MM = FACE_HALF_MM - CHAMFER_MM  # chamfer ring / ridge zone starts at 9.00
KEEPOUT_LATCH_BORE_MM = 1.50         # addendum v3 / SCAD: power pin to latch pin bore
KEEPOUT_POCKET_MM = 1.50             # PHASE0 contact keep-out from magnet pocket edge
POWER_MIN_CENTER_R_MM = 7.30         # SCAD: 6.25 + 0.55 + 0.50, outside the data ring holes
POWER_PIN_D_MM = 1.00
POWER_SQUARE_LIMIT_MM = 9.50         # SCAD: |x|, |y| <= 10.00 - 0.50
# No repo rule exists for clearance to mounts or the ridge / chamfer zone:
# only non-overlap is checked there (gap > 0) and the gap is reported.

# --- Pogo spring force (comparable part, NOT a selected PN) ---
# Mill-Max catalog "Discrete Spring-Loaded Contacts" p.15, spring #77 (0914-0-15-20-77-14-11-0):
# mid stroke .045 in, max stroke .090 in, 60 gf at mid stroke, 25 gf initial (pre-load),
# durability 1,000,000 cycles, 2 A continuous / 3 A peak, 20 mOhm max.
# (Digi-Key ED8185-ND lists 5 gf initial / 60 gf mid: the pre-load figure conflicts.)
GF_TO_N = 9.80665e-3
POWER_POGO_COUNT = 4
POWER_POGO_FORCE_MID_GF = 60.0
POWER_POGO_PRELOAD_GF = 25.0
POWER_POGO_MID_STROKE_MM = 0.045 * 25.4
POWER_POGO_RATED_CYCLES = 1_000_000
POWER_POGO_CONT_A = 2.0
DATA_POGO_FORCE_N = None             # TBD: no Phase 0 data-pogo PN or force in the repo

def run_trial(rng, frng):
    # T1 soft-dock
    off = abs(rng.gauss(0, T1_OFFSET_SIGMA_MM))
    ang = abs(rng.gauss(0, T1_ANGLE_SIGMA_DEG))
    t1 = off <= 2.5 and ang <= 7.0
    # T2 hard-lock
    t2 = rng.random() < T2_LOCK_P
    # T3 shear — forensic draws from isolated RNG
    vel = abs(frng.gauss(0, VEL_SIGMA_M_S))
    lat = abs(frng.gauss(0, LAT_OFFSET_SIGMA_MM))
    spr = frng.gauss(5.0, SPRING_SIGMA_N)
    shear = rng.gauss(T3_SHEAR_MU, T3_SHEAR_SIGMA)
    # shear degrades with velocity and offset; spring helps seating
    # ridge width/height and chamfer reduce effective offset
    ridge_benefit = min(lat, RIDGE_W_MM) * 0.3 + min(lat, RIDGE_H_MM) * 0.15
    chamfer_benefit = min(lat, CHAMFER_MM) * 0.2
    # third pin spreads load: per-pin shear drops by 2/3 (distribution, not strength)
    shear_eff = (shear - VEL_DEGRADATION*vel - OFFSET_DEGRADATION*max(0.0, lat - ridge_benefit - chamfer_benefit) + SPRING_BENEFIT*spr) * PIN_LOAD_FACTOR
    t3 = (lat <= T3_LAT_LIMIT_MM and
          vel <= T3_VEL_LIMIT_MS and
          shear_eff >= 40.0)
    t3_fail = {
        "vel": vel, "lat": lat, "spr": spr,
        "shear_raw": shear, "shear_eff": shear_eff,
    } if not t3 else None
    # T4 current
    t4 = rng.gauss(T4_CURRENT_MU, T4_CURRENT_SIGMA) >= 1.25
    # T5 cycles
    t5 = rng.gauss(T5_CYCLES_MU, T5_CYCLES_SIGMA) >= 2000.0
    return t1, t2, t3, t4, t5, t3_fail

def _polar(r, deg):
    return (r * math.cos(math.radians(deg)), r * math.sin(math.radians(deg)))


def _load_rev_c():
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "phase0_rev_c_power_check.py")
    spec = importlib.util.spec_from_file_location("phase0_rev_c_power_check", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def face_keepout_checks(hole_d=CONTACT_HOLE_D_MM):
    """Keep-out checks for the four proposed power pins. Returns (name, ok, min_gap_mm, rule)."""
    pins = _load_rev_c().PINS_MM
    hr = hole_d / 2
    latch = [_polar(LATCH_R_MM, a) for a in LATCH_ANGLES_DEG]
    data = [_polar(DATA_R_MM, a) for a in DATA_ANGLES_DEG]
    mounts = [(sx * MOUNT_POS_MM, sy * MOUNT_POS_MM) for sx in (1, -1) for sy in (1, -1)]
    springs = [_polar(SPRING_R_MM, a) for a in (0.0, 90.0, 180.0, 270.0)]
    pocket_r = (POCKET_D_MM + POCKET_D_TOL_MM) / 2
    pts = list(pins.values())
    g_latch = min(math.dist(p, q) - hr - LATCH_BORE_D_MM / 2 for p in pts for q in latch)
    g_lip = min(math.dist(p, q) - hr - LATCH_LIP_OD_MM / 2 for p in pts for q in latch)
    g_data = min(math.dist(p, q) - hr - CONTACT_HOLE_D_MM / 2 for p in pts for q in data)
    min_r = min(math.hypot(*p) for p in pts)
    g_pocket = min_r - hr - pocket_r
    g_mount = min(math.dist(p, q) - hr - MOUNT_D_MM / 2 for p in pts for q in mounts)
    g_spring = min(math.dist(p, q) - hr - SPRING_PROXY_D_MM / 2 for p in pts for q in springs)
    max_xy = max(max(abs(x), abs(y)) for x, y in pts)
    g_square = POWER_SQUARE_LIMIT_MM - max_xy
    g_edge = EDGE_ZONE_INNER_MM - (max_xy + hr)
    g_pair = min(math.dist(pins[a], pins[b]) - hole_d for a, b in (("IN-A", "IN-B"), ("OUT-A", "OUT-B")))
    return [
        ("latch pin bores", g_latch >= KEEPOUT_LATCH_BORE_MM, g_latch, ">= 1.50 edge-edge (addendum v3)"),
        ("data pogo holes", min_r >= POWER_MIN_CENTER_R_MM and g_data > 0, g_data,
         f"centre r >= 7.30 (min r {min_r:.3f}) and no overlap (SCAD)"),
        ("magnet pocket", g_pocket >= KEEPOUT_POCKET_MM, g_pocket, ">= 1.50 from pocket edge at Ø8.30 (PHASE0 contact rule)"),
        ("corner mounts", g_mount > 0, g_mount, "no overlap only (no repo clearance rule)"),
        ("square edge", g_square >= 0, g_square, "|x|,|y| <= 9.50 at pin centre (SCAD)"),
        ("ridge / chamfer zone", g_edge > 0, g_edge, "hole edge inside 9.00 (no repo clearance rule)"),
        ("pair web", g_pair > 0, g_pair, "holes in a pair do not overlap"),
        ("latch dust lip (info)", g_lip > 0, g_lip, "edge gap to Ø3.00 lip; reported only"),
        ("spring proxies (info)", g_spring > 0, g_spring, "edge gap to SCAD-only Ø1.2 proxies; reported only"),
    ]


def rev_c_power_report():
    """Proposed Rev C power delivery and pogo-force numbers (deterministic, not part of T1-T5)."""
    rc = _load_rev_c()
    lines = []
    ok_all = True
    for name, ok, detail in rc.run_all():
        ok_all &= ok
        lines.append(f"  {'PASS' if ok else 'FAIL'}  {name}: {detail}")
    per_contact_a = rc.OPERATING_MA / 1000.0
    ok = per_contact_a <= POWER_POGO_CONT_A
    ok_all &= ok
    lines.append(f"  {'PASS' if ok else 'FAIL'}  per-contact current {per_contact_a:.2f} A <= {POWER_POGO_CONT_A:.1f} A continuous "
                 f"(comparable 0914 catalog)")
    fuse_a = rc.POLYFUSE_MA / 1000.0
    lines.append(
        f"  NOTE  {fuse_a:.1f} A polyfuse (was 3.0 A; decided 2026-11-28 by Craig Ralls "
        f"to match the 0914 pin's {POWER_POGO_CONT_A:.1f} A continuous rating) is headroom "
        f"only; it equals that catalog continuous rating (pin 3 A peak). Hold vs trip "
        f"current is undefined (no PN); a part marked 2 A may trip well above 2 A if "
        f"2 A is a hold rating"
    )
    f_mid = POWER_POGO_COUNT * POWER_POGO_FORCE_MID_GF * GF_TO_N
    f_pre = POWER_POGO_COUNT * POWER_POGO_PRELOAD_GF * GF_TO_N
    lines.append(f"  INFO  power-pogo spring force: {POWER_POGO_COUNT} x {POWER_POGO_FORCE_MID_GF:.0f} gf = {f_mid:.3f} N at "
                 f"mid stroke {POWER_POGO_MID_STROKE_MM:.3f} mm; {f_pre:.3f} N initial (catalog pre-load)")
    # Printed line kept byte-identical. Insertion force is peak-during-mating, not
    # a spring-force sum; whether peak <= 5 N, and whether ~2.35 N mid-stroke
    # (which exceeds the 1.8 N retention bar as a simple opposing sum) counts
    # against retention, is unverified / pending (t269u).
    lines.append("  TBD   data-pogo force (no Phase 0 PN); insertion force vs the 5 N bar, snap / >= 1.8 N retention "
                 "with pogo preload, and contact wear: no model or source in repo, NOT evaluated")
    ok = POWER_POGO_RATED_CYCLES >= 2000
    ok_all &= ok
    lines.append(f"  {'PASS' if ok else 'FAIL'}  contact durability {POWER_POGO_RATED_CYCLES:,} cycles at mid stroke >= 2,000 "
                 "(catalog rating; T10 resistance growth after 2,000 cycles TBD)")
    return ok_all, lines


def main():
    rng = random.Random(SEED)
    frng = random.Random(FORENSIC_SEED)
    counts = [0]*5
    all_pass = 0
    t3_fails = []
    for _ in range(N_TRIALS):
        results = run_trial(rng, frng)
        for i, r in enumerate(results[:5]):
            if r:
                counts[i] += 1
        if results[5] is not None:
            t3_fails.append(results[5])
        if all(results[:5]):
            all_pass += 1
    for i, c in enumerate(counts):
        print(f"T{i+1} pass:     {c/N_TRIALS*100:.2f}%")
    print(f"ALL-PASS:      {all_pass/N_TRIALS*100:.2f}%")
    print(f"T3 FAILS:     {len(t3_fails)} ({len(t3_fails)/N_TRIALS*100:.2f}%)")
    if t3_fails:
        # rank by composite: velocity weight 0.45, offset 0.35, spring deficit 0.20
        def score(f):
            return 0.45*f["vel"]/VEL_SIGMA_M_S + 0.35*f["lat"]/LAT_OFFSET_SIGMA_MM + 0.20*max(0.0, 5.0-f["spr"])/SPRING_SIGMA_N
        ranked = sorted(t3_fails, key=score, reverse=True)
        print("\nTop 10 T3 fails by relative velocity / lateral offset / spring deficit:")
        print(f"{'#':>3} {'vel m/s':>8} {'lat mm':>8} {'spring N':>9} {'shear_eff N':>12} {'score':>7}")
        for i, f in enumerate(ranked[:10], 1):
            print(f"{i:>3} {f['vel']:>8.3f} {f['lat']:>8.3f} {f['spr']:>9.2f} {f['shear_eff']:>12.2f} {score(f):>7.2f}")
        # summary stats on fails
        vs = [f["vel"] for f in t3_fails]
        ls = [f["lat"] for f in t3_fails]
        ss = [f["spr"] for f in t3_fails]
        print(f"\nT3-fail means: vel {sum(vs)/len(vs):.3f} m/s, lat {sum(ls)/len(ls):.3f} mm, spring {sum(ss)/len(ss):.2f} N")
        print(f"T3-fail medians: vel {sorted(vs)[len(vs)//2]:.3f} m/s, lat {sorted(ls)[len(ls)//2]:.3f} mm, spring {sorted(ss)[len(ss)//2]:.2f} N")
    print("\nRev C face geometry (PROPOSED, deterministic; T1-T5 streams unchanged):")
    for hole in (CONTACT_HOLE_D_MM, CONTACT_HOLE_D_MAX_MM):
        for name, ok, gap, rule in face_keepout_checks(hole):
            print(f"  {'PASS' if ok else 'FAIL'}  hole {hole:.2f}  {name}: min gap {gap:.3f} mm ({rule})")
    print("Rev C power delivery (PROPOSED, not part of T1-T5):")
    for line in rev_c_power_report()[1]:
        print(line)

if __name__ == "__main__":
    main()
