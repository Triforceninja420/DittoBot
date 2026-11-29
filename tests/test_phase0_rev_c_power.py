"""PROPOSED Rev C power checks (addendum v3). Separate from the scored Monte Carlo."""
import importlib.util
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

spec = importlib.util.spec_from_file_location(
    "phase0_rev_c_power_check", os.path.join(ROOT, "sims", "phase0_rev_c_power_check.py")
)
rc = importlib.util.module_from_spec(spec)
spec.loader.exec_module(rc)


def test_all_proposed_checks_pass():
    for name, ok, detail in rc.run_all():
        assert ok, f"{name}: {detail}"


def test_chain_limit_exact():
    assert rc.hop_drop_mv(8) == 500
    assert rc.hop_drop_mv(9) > rc.CHAIN_DROP_CAP_MV


def test_t11_band_does_not_oscillate():
    assert rc.soc_gate(True, 19) is False
    assert rc.soc_gate(False, 21) is True
    assert rc.soc_gate(True, 20) is True
    assert rc.soc_gate(False, 20) is False


def test_firmware_constants_agree():
    # Text cross-check only: the proposed spec must match the Rev C firmware constants.
    with open(os.path.join(ROOT, "firmware", "pulse_driver.cpp"), encoding="utf-8") as f:
        src = f.read()

    def val(name):
        m = re.search(rf"\b{name}\s*=\s*(-?[0-9.]+)", src)
        assert m, name
        return float(m.group(1))

    assert val("THERMAL_THRESHOLD_C") == rc.THERMAL_THRESHOLD_C
    assert val("THERMAL_HYSTERESIS_C") == rc.THERMAL_HYSTERESIS_C
    assert val("PWR_OUT_LIMIT_MA") == rc.OPERATING_MA
    assert val("PWR_SOC_OFF_AT_OR_BELOW") == rc.SOC_OFF_AT_OR_BELOW
    assert val("PWR_SOC_ON_AT_OR_ABOVE") == rc.SOC_ON_AT_OR_ABOVE


def test_monte_carlo_power_pin_keepouts_pass():
    # JAD-21: the Phase 0 MC face model must keep the four power pins clear at nominal and max-accept hole OD.
    mspec = importlib.util.spec_from_file_location("phase0_mc_rev_c", os.path.join(ROOT, "sims", "phase0_monte_carlo.py"))
    mc = importlib.util.module_from_spec(mspec)
    mspec.loader.exec_module(mc)
    for hole in (mc.CONTACT_HOLE_D_MM, mc.CONTACT_HOLE_D_MAX_MM):
        for name, ok, gap, rule in mc.face_keepout_checks(hole):
            assert ok, f"{hole} {name}: {gap:.3f} ({rule})"
    assert mc.rev_c_power_report()[0]
