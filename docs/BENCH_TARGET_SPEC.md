# Phase 0 bench target spec — retention and insertion force

Status: **PROPOSED**, pending formal Rev C approval and a T1 / release measurement.  
Author: Craig Ralls  
Parent: DB-P0-FACE-TP-001 Rev A, **2026-11-23b**  
This file does not change any locked Phase 0 number. Locked bars stay as they are in [`PHASE0.md`](PHASE0.md) and [`LOCKS.md`](LOCKS.md) until an author decision says otherwise.

It exists because the four proposed Rev C power pins add spring force that the locked insertion and retention bars do not yet have a measured answer for. See also [`DISCREPANCIES.md`](DISCREPANCIES.md) §3 and the insertion-force definition in [`PHASE0.md`](PHASE0.md) (Capture).

---

## 1. Retention gap

### What is already locked

- Release / retention: magnet-pull retention **≥ 1.8 N** via the Option A sliding pin ([`LOCKS.md`](LOCKS.md) Phase 0 test 5; [`PHASE0.md`](PHASE0.md) success test 5). This number is not retuned here.

### What the proposed power pins add (catalog, not a measurement)

The comparable power-pin part cited in the Phase 0 BOM is Mill-Max `0914-0-15-20-77-14-11-0` (not a selected PN; plunger 1.07 mm vs the Rev C 1.00 mm spec). Catalog spring **#77**, mid-stroke force **60 gf** (0.045 in / 1.14 mm mid stroke; 0.090 in / 2.29 mm max stroke; 25 gf initial / pre-load). Four pins at mid stroke:

`4 × 60 gf × 9.80665e-3 N/gf = 2.354 N` ≈ **2.35 N**.

Sources: Mill-Max *Discrete Spring-Loaded Contacts* catalog, spring-#77 table (75 / 76 / 77 are all 60 gf at mid stroke and are not interchangeable); the same #77 / 60 gf figures appear on the 0914 series page of the 2021 catalog (`023M-028M`, p. 25) and on the RS-hosted catalog sheet used in JAD-21. Mill-Max's product page lists durability up to 1,000,000 cycles at mid-stroke.

If those mid-stroke forces are treated as a simple push-apart sum, **2.35 N exceeds the locked ≥ 1.8 N retention bar**. Whether they should be treated that way is exactly the open question in [`DISCREPANCIES.md`](DISCREPANCIES.md) §3 (peak-versus-sum, and direction: retention is a hold / pull-apart bar, not a mating-peak). That is not decided here.

### Bench (PROPOSED)

Measure the actual release / separation force of the mated 20 mm face **with the pins at working stroke** (working stroke itself is **TBD**: the Phase 0 wipe is 0.30–0.50 mm for the data ring and ≥ 0.5 mm for the proposed power pins, which is not the same as the 0914 mid stroke of 1.14 mm). Use the fixture and gauge in §3.

Record, as a minimum:

- Separation force, article as-built (seating springs + latch / magnet + whatever contacts are fitted), pins at working stroke.
- The same measurement with the four proposed power pins fitted vs a no-power-pin control, if a control article is available.
- Per-pin power-pin spring force at working stroke (§2), so the bench can compare a measured push-apart increment to the 2.35 N catalog mid-stroke figure.

**Margin (PROPOSED, not a lock):** pass if the measured net hold (separation force at working stroke, after the power pins are fitted) is still ≥ 1.8 N. If the net push-apart from the power pins reduces hold below that bar, do **not** silently change 1.8 N. Choose one of the two paths below; both need an author decision before Phase 0 sign-off.

### If the net push-apart exceeds the margin

1. **Qualify a lower-force power-pin spring (PROPOSED target, not a selected part).** Target about **30–40 gf per pin** at mid / working stroke (~0.29–0.39 N each, ~1.18–1.57 N for four), which would sit under the 1.8 N bar as a simple sum. **No such spring is listed for the 0914 body.** The 2021 catalog shows `0914-X-15-20-77-14-11-0` only (spring #77, 60 gf). Mill-Max's low-force announcement (springs **#50, #72, #62**, drop-in on *some* series; [mill-max.com low-force options](https://www.mill-max.com/products/new/introducing-low-force-spring-options-for-high-reliability-spring-loaded-interconnects)) does not list an 0914 variant, and none of the published examples is in the 30–40 gf band. The closest published mid-stroke figure is **#72 at 45 gf** on `0933-0-15-20-72-14-11-0` and `0992-0-15-20-72-14-11-0` (45 gf vs 60 gf for #75 on those wire-termination series). 45 gf × 4 ≈ 1.77 N, which is still close to 1.8 N, is above the 30–40 gf target, and those part numbers are not 0914s. Whether #72, or any other lower-force spring, can be assembled into an 0914 body is **TBD** (Mill-Max technical services; do not invent a PN). Data-pogo force is also **TBD** (no Phase 0 data-pogo PN).

2. **Raise the retention spec, with written justification.** That is an author decision. The locked **≥ 1.8 N** figure stays until that decision is recorded.

### Pass / fail (retention)

| Check | Limit | Status | Result |
| :---- | :---- | :---- | :---- |
| Locked release / retention | ≥ 1.8 N | **Locked** (unchanged) | fail if measured separation force, pins at working stroke, is < 1.8 N |
| Catalog mid-stroke sum, four #77 springs | ~2.35 N vs 1.8 N | Flag only (open definition) | 2.35 N > 1.8 N as a simple opposing sum; not a bench fail by itself |
| Measured power-pin push-apart at working stroke | Report vs 2.35 N catalog and vs 1.8 N bar | **PROPOSED** | TBD (no measurement yet) |
| Lower-force variant, if path 1 is chosen | ~30–40 gf/pin mid-stroke (~1.18–1.57 N for four) | **PROPOSED** target; PN **TBD** | fail if a selected variant is above the agreed target, or if no variant is qualified and path 2 is not taken |
| Raised retention bar, if path 2 is chosen | New bar, with justification | Author decision; 1.8 N stays until then | fail if the new bar is declared without justification, or if the article misses the new bar |

---

## 2. Insertion verification

Insertion force is already defined in [`PHASE0.md`](PHASE0.md) / [`LOCKS.md`](LOCKS.md): the **peak** force measured during mating (the maximum of a force-displacement trace over the stroke), not the arithmetic sum of every pin's rated spring force. The locked bar is **≤ 5 N**. That definition does not, by itself, prove the peak stays ≤ 5 N with the four proposed power pins. This section is the verification.

### Fixture and window (PROPOSED procedure; locked window)

An instrumented mating fixture records the force-displacement trace for the **full 10-contact face** (six data + four proposed power) inside the locked T1 window: **≤ 2.5 mm** lateral and **≤ 7°** angular ([`LOCKS.md`](LOCKS.md) Phase 0 test 2; [`PHASE0.md`](PHASE0.md) success test 2).

Conditions, at least:

- Nominal 0 mm / 0°.
- Corner cases at the edge of the locked window (the exact corner set is **TBD**; include the extremes of lateral and angle, and a combined corner, once the fixture's travel is known).

The 5.00 N seating springs stay; they are a separate locked figure, not an insertion-force summand.

### Per-pin spring force

Measure each contact's spring force individually at working stroke (six data + four power). Working stroke **TBD**, as in §1.

- Power pins: compare to the catalog **60 gf** nominal at mid stroke for spring #77 (comparable 0914). Mid stroke and working stroke may differ; report both if both are taken.
- Data ring: **TBD**. There is no Phase 0 data-pogo part number and no in-repo force figure. Do not use the 25 mm Mill-Max 0906 number as if it were selected.

### Sum vs peak

For each mating trace, report:

- Peak force over the stroke (this is the insertion-force value).
- Arithmetic sum of the ten individual spring forces at working stroke, plus the 5.00 N seating-spring figure if it is acting during the same stroke.
- Peak minus that sum, or a short note on why they differ (staggered engagement, chamfer/ridge assistance, magnet pull, wipe timing).

The point is to **validate whether the peak-only definition is safe**: a peak ≤ 5 N can still hide a large spring-force sum, and a sum above 5 N does not automatically fail the locked bar. If the measured peak exceeds 5 N, the power pins must be **derated** (lower-force spring, or another author-approved change) **before Phase 0 sign-off**. Do not change the 5 N bar in this file.

### Pass / fail (insertion)

| Check | Limit | Status | Result |
| :---- | :---- | :---- | :---- |
| Peak insertion force, full 10-contact face, inside the T1 window (0/0 and corners) | ≤ 5 N | **Locked** (unchanged) | fail if any required condition has peak > 5 N |
| If peak > 5 N | Power pins derated before Phase 0 sign-off | **PROPOSED** path; 5 N bar stays | fail to sign off until derating (or another author decision) and a retest peak ≤ 5 N |
| Per-pin power-pin spring at working stroke | 60 gf nominal (catalog #77 mid-stroke) | **PROPOSED** comparison; working stroke TBD | report; out-of-family values are a flag, not an automatic fail |
| Per-pin data-pogo spring at working stroke | **TBD** (no PN) | **TBD** | report only |
| Sum of rated / measured spring forces vs the measured peak | No locked limit on the sum | **PROPOSED** comparison | report; used to judge whether the peak-only definition is safe, not to retune 5 N |

---

## 3. Measurement protocol (PROPOSED)

### Equipment

- **Force gauge / load cell**, resolution **≤ 0.01 N** (**PROPOSED**; 0.01 N is 2% of the 0.5 N gap between 2.35 N and 1.8 N, and 0.2% of the 5 N insertion bar). Calibrated. A gauge that cannot resolve 0.01 N is **TBD** as a substitute, not assumed to be good enough.
- **Instrumented mating fixture** that records a force-displacement trace over the full stroke (peak extraction must come from the trace, not from a single guessed point).
- **XY + tilt alignment stage** that can place the article at 0/0 and at the locked T1 extremes (≤ 2.5 mm, ≤ 7°). Stage resolution **TBD** (must be fine enough to hold the article inside the window).
- Face partner or fixture plate with mating receptacles for the six data contacts and the four proposed power pins (see [`dittobot/TEST_RIG.md`](dittobot/TEST_RIG.md)). Pulse bank never on any face contact.

### Conditions

- **≥ 10 insertions per condition** (**PROPOSED** sample size). Conditions: 0/0 nominal, plus the agreed corner set.
- **21 °C** room temperature unless a thermal chamber is available. If a chamber is used, record the actual temperature; an elevated-temperature insertion / retention matrix is **TBD** and is not required by this file. (The locked 60 °C snap check is a different test; do not reuse it as an insertion bar.)
- Working stroke, wipe, and which contacts are fitted must be in the record.

### Reporting format

For every condition, report **mean, maximum, and standard deviation** of:

- Peak insertion force (N).
- Separation / retention force at working stroke (N).
- Per-pin spring force at working stroke (N or gf), data and power, individually.

Also report the sum-vs-peak comparison in §2, the raw traces (or a pointer to them), fixture identity, gauge identity and calibration date, temperature, and sample size.

Credit follows the measurement. Catalog and simulation numbers are the bar or the comparison, not the credit. Fill [`MEASUREMENT_CARD.md`](MEASUREMENT_CARD.md) with the measured peaks and retention values.

### Acceptance criteria (summary)

| Item | Criterion | Status |
| :---- | :---- | :---- |
| Insertion peak, every required condition | ≤ 5 N | **Locked** |
| Insertion peak > 5 N | Derate power pins and retest before Phase 0 sign-off | **PROPOSED** path |
| Release / retention, pins at working stroke | ≥ 1.8 N | **Locked** |
| If net push-apart drives hold below 1.8 N | Path 1 (lower-force variant, target ~30–40 gf/pin, PN **TBD**) or path 2 (raise the bar, author decision). 1.8 N stays until then. | **PROPOSED** paths |
| Per-pin power spring | Compare to 60 gf catalog nominal | **PROPOSED** |
| Per-pin data spring | **TBD** (no PN) | **TBD** |
| Sum vs peak | Reported; used to judge the peak-only definition | **PROPOSED** |
| Sample / temperature / gauge | ≥ 10 insertions per condition; 21 °C unless chambered; gauge ≤ 0.01 N | **PROPOSED** |

No measurement in this file has been taken. Nothing here claims that ≤ 5 N or ≥ 1.8 N has been shown to hold with the four proposed power pins.
