#!/usr/bin/env python3
"""PROPOSED Rev C power checks for the Phase 0 face (arithmetic only).

Source: docs/dittobot_power_addendum_v3.txt (Rev C, 2026-11-28-PWR-C,
parent DB-P0-FACE-TP-001 Rev A, 2026-11-23b). Author: Craig Ralls.

STATUS: PROPOSED, pending formal Rev C approval. Nothing here is a locked
Phase 0 number, and nothing here feeds T1-T5 or the scored Mars Monte Carlo.
sims/phase0_monte_carlo.py imports these checks only for its proposed
Rev C report block (JAD-21); this module does not import it. T8-T11 are
proposed tests, not locked bars. These are paper arithmetic checks, not
measurements and not a model of the hardware.

Run: python3 sims/phase0_rev_c_power_check.py
"""
import math
import sys
from fractions import Fraction

# --- Proposed Rev C power spec (addendum v3) ---
BUS_MV = 12_000                 # 12 V face bus (inherited)
OPERATING_MA = 1_250            # 1.25 A inherited contact-bus cap
POLYFUSE_MA = 2_000             # 2 A auto-reset polyfuse: HEADROOM, not an operating rating (was 3.0 A; decided 2026-11-28 by Craig Ralls to match the 0914 pin's 2 A continuous rating)
HOP_MOHM = 50                   # pass-through <= 50 mOhm per hop
MAX_MODULES = 8                 # max modules per tap at 1.25 A
CHAIN_DROP_CAP_MV = 500         # 0.5 V chain drop cap
T9_MODULES = 3                  # T9: 3-module chain
T9_MIN_IN_MV = 11_500           # T9: module 3 in >= 11.5 V
THERMAL_THRESHOLD_C = 41.0      # Phase 0 skin cap (firmware governor trip)
THERMAL_HYSTERESIS_C = 5.0      # clears at 36 C
SOC_OFF_AT_OR_BELOW = 19        # T11: power-out off at 19% SoC
SOC_ON_AT_OR_ABOVE = 21         # T11: power-out on at 21% SoC

# Four proposed pins: in pair + out pair, 1.0 mm, 2.5 mm pitch per pair.
PIN_DIAMETER_MM = 1.0
PIN_PITCH_MM = 2.5
PAIR_RADIUS_MM = 8.60
PAIR_ANGLES_DEG = (30.0, 210.0)  # in pair at 30 deg, out pair at 210 deg
PITCH_AXIS_DEG = 60.0
PINS_MM = {                      # addendum v3 section 2, origin at face centre
    "IN-A": (6.8228, 3.2175),
    "IN-B": (8.0728, 5.3825),
    "OUT-A": (-6.8228, -3.2175),
    "OUT-B": (-8.0728, -5.3825),
}


def hop_drop_mv(hops, current_ma=OPERATING_MA, hop_mohm=HOP_MOHM):
    """Chain drop in mV for `hops` pass-throughs (exact: mOhm x mA = uV)."""
    return Fraction(hops * hop_mohm * current_ma, 1000)


def check_chain_limit():
    per_hop = hop_drop_mv(1)
    total = hop_drop_mv(MAX_MODULES)
    ok = per_hop == Fraction(125, 2) and total == CHAIN_DROP_CAP_MV
    ok = ok and hop_drop_mv(MAX_MODULES + 1) > CHAIN_DROP_CAP_MV  # 9 modules would exceed the cap
    nine = float(hop_drop_mv(MAX_MODULES + 1))
    return ok, (f"{MAX_MODULES} x {HOP_MOHM} mOhm x {OPERATING_MA} mA = {float(total):.1f} mV "
                f"(cap {CHAIN_DROP_CAP_MV} mV); 9 modules = {nine:.1f} mV")


def check_t9():
    # AMBIGUOUS in the addendum: a 3-module chain has 2 pass-throughs between
    # module 1 and module 3. The conservative 3-hop reading is also checked.
    two = BUS_MV - hop_drop_mv(T9_MODULES - 1)
    three = BUS_MV - hop_drop_mv(T9_MODULES)
    ok = two >= T9_MIN_IN_MV and three >= T9_MIN_IN_MV
    return ok, f"2 hops: {float(two):.1f} mV, 3 hops: {float(three):.1f} mV (need >= {T9_MIN_IN_MV} mV)"


def soc_gate(prev_on, soc):
    """Model of the T11 power-out SoC gate (mirrors firmware rev_c_soc_allows_out).

    Unknown SoC (< 0) forces off. In the 20% band the previous state holds.
    """
    if soc < 0 or soc <= SOC_OFF_AT_OR_BELOW:
        return False
    if soc >= SOC_ON_AT_OR_ABOVE:
        return True
    return prev_on


def check_t11():
    ok = True
    ok = ok and soc_gate(True, 19) is False and soc_gate(False, 21) is True
    ok = ok and soc_gate(True, 20) is True and soc_gate(False, 20) is False
    ok = ok and soc_gate(True, -1) is False
    # No oscillation in the band: this sequence may only toggle twice (off at 19, on at 21).
    state, toggles = True, 0
    for soc in (22, 20, 20, 19, 20, 20, 21, 20):
        new = soc_gate(state, soc)
        toggles += new != state
        state = new
    ok = ok and toggles == 2 and state is True
    return ok, f"off at <= {SOC_OFF_AT_OR_BELOW}%, on at >= {SOC_ON_AT_OR_ABOVE}%, band holds, toggles={toggles}"


def check_pin_geometry():
    ok = True
    for name, (x, y) in PINS_MM.items():
        # Each pin must be half a pitch from its pair centre along the pitch axis.
        if name.startswith("IN"):
            cx = PAIR_RADIUS_MM * math.cos(math.radians(PAIR_ANGLES_DEG[0]))
            cy = PAIR_RADIUS_MM * math.sin(math.radians(PAIR_ANGLES_DEG[0]))
            sign = -1.0 if name == "IN-A" else 1.0
        else:
            cx = PAIR_RADIUS_MM * math.cos(math.radians(PAIR_ANGLES_DEG[1]))
            cy = PAIR_RADIUS_MM * math.sin(math.radians(PAIR_ANGLES_DEG[1]))
            sign = 1.0 if name == "OUT-A" else -1.0  # out pair is the 180 deg mirror of the in pair
        ex = cx + sign * (PIN_PITCH_MM / 2) * math.cos(math.radians(PITCH_AXIS_DEG))
        ey = cy + sign * (PIN_PITCH_MM / 2) * math.sin(math.radians(PITCH_AXIS_DEG))
        ok = ok and abs(ex - x) < 5e-4 and abs(ey - y) < 5e-4
    ia, ib, oa, ob = (PINS_MM[k] for k in ("IN-A", "IN-B", "OUT-A", "OUT-B"))
    ok = ok and abs(math.dist(ia, ib) - PIN_PITCH_MM) < 5e-4 and abs(math.dist(oa, ob) - PIN_PITCH_MM) < 5e-4
    ok = ok and abs(ia[0] + oa[0]) < 1e-9 and abs(ia[1] + oa[1]) < 1e-9  # out pair is the 180 deg mirror
    return ok, "v3 coordinates match r 8.60 at 30/210 deg, pitch 2.5 mm along 60 deg (arithmetic only, no keep-out model)"


def check_ratings_and_thermal():
    ok = POLYFUSE_MA > OPERATING_MA                       # headroom, not an operating rating
    ok = ok and THERMAL_THRESHOLD_C == 41.0 and THERMAL_THRESHOLD_C - THERMAL_HYSTERESIS_C == 36.0
    ok = ok and BUS_MV == 12_000 and OPERATING_MA == 1_250
    return ok, "12 V / 1.25 A bus, 2 A polyfuse headroom (was 3.0 A), 41 C trip clears at 36 C"


CHECKS = (
    ("chain limit (max 8 modules at 1.25 A)", check_chain_limit),
    ("T9 3-module chain >= 11.5 V", check_t9),
    ("T11 power-out SoC hysteresis", check_t11),
    ("pin geometry arithmetic (v3 coordinates)", check_pin_geometry),
    ("bus / polyfuse headroom / 41 C", check_ratings_and_thermal),
)


def run_all():
    return [(name, *fn()) for name, fn in CHECKS]


def main():
    print("Rev C power checks - PROPOSED, pending formal approval; not part of the scored Monte Carlo")
    results = run_all()
    for name, ok, detail in results:
        print(f"{'PASS' if ok else 'FAIL'}  {name}: {detail}")
    return 0 if all(ok for _, ok, _ in results) else 1


if __name__ == "__main__":
    sys.exit(main())
