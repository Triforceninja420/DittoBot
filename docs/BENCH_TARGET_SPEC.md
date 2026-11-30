# Phase 0 bench target spec — retention and insertion force

Status: **PROPOSED**, pending formal Rev C approval and a T1 / release measurement.  
Author: Craig Ralls  
Parent: DB-P0-FACE-TP-001 Rev A, **2026-11-23b**  
This file does not change any locked Phase 0 number. Locked bars stay as they are in [`PHASE0.md`](PHASE0.md) and [`LOCKS.md`](LOCKS.md) unless an author decision says otherwise. Retention decision below (2026-11-28, Decided by Craig Ralls): keep ≥ 1.8 N; route is lower-force power-pin springs. The power-pin part number is still pending.

It exists because the four proposed Rev C power pins add spring force that the locked insertion and retention bars do not yet have a measured answer for. See also [`DISCREPANCIES.md`](DISCREPANCIES.md) §3 and the insertion-force definition in [`PHASE0.md`](PHASE0.md) (Capture).

**UNVERIFIED (t282u).** The locked bars are unchanged: magnet-pull retention **≥ 1.8 N**, insertion **peak ≤ 5 N**. Whether a 10-contact face (six data pogos plus four proposed power pins) still meets those bars is **not verified**. The catalog ~2.35 N mid-stroke push-apart of a comparable Mill-Max 0914 / spring #77 (4 × 60 gf) can exceed 1.8 N as a simple opposing sum; that arithmetic is not a measurement, and the decided lower-force spring route has no selected PN. Before either result may be marked verified, run a bench mating-force measurement per §3 of this file, or produce an FEA / mating-force model. Catalog figures, implied sums, and simulation bars are not a substitute. No new force number is invented here.

---

## 1. Retention gap

### What is already locked

- Release / retention: magnet-pull retention **≥ 1.8 N** via the Option A sliding pin ([`LOCKS.md`](LOCKS.md) Phase 0 test 5; [`PHASE0.md`](PHASE0.md) success test 5). This number is not retuned here.

### What the proposed power pins add (catalog, not a measurement)

The comparable power-pin part cited in the Phase 0 BOM is Mill-Max `0914-0-15-20-77-14-11-0` (not a selected PN; plunger 1.07 mm vs the Rev C 1.00 mm spec). Catalog spring **#77**, mid-stroke force **60 gf** (0.045 in / 1.14 mm mid stroke; 0.090 in / 2.29 mm max stroke; 25 gf initial / pre-load). Four pins at mid stroke:

`4 × 60 gf × 9.80665e-3 N/gf = 2.354 N` ≈ **2.35 N**.

Sources: Mill-Max *Discrete Spring-Loaded Contacts* catalog, spring-#77 table (75 / 76 / 77 are all 60 gf at mid stroke and are not interchangeable); the same #77 / 60 gf figures appear on the 0914 series page of the 2021 catalog (`023M-028M`, p. 25) and on the RS-hosted catalog sheet used in JAD-21. Mill-Max's product page lists durability up to 1,000,000 cycles at mid-stroke.

If those mid-stroke forces are treated as a simple push-apart sum, **2.35 N exceeds the locked ≥ 1.8 N retention bar**. The direction and the arithmetic are made explicit below.

**Decision (2026-11-28, Decided by Craig Ralls):** keep the locked **≥ 1.8 N** retention bar. The route is **lower-force power-pin springs**, not raising the bar. No power-pin part is selected yet.

**PRE-ORDER GATE.** Mill-Max spring **#72** mid-stroke force is contradicted in the published sources: **35 gf** in the 2021 catalog (`023M-028M`) vs **45 gf** in the low-force announcement (on 0933/0992). That conflict **must be confirmed directly with Mill-Max in writing** before any part is selected or ordered. No part may be selected on a contradicted value. This file does not contact the vendor.

### Direction and net-hold math (repo numbers only)

A compressed pogo spring pushes the plunger out. On a mated face that push is **away from the partner**, i.e. it opposes axial hold. Retention is a hold / pull-apart bar, not a mating-peak. Under that direction, a simple model is:

`net hold = available axial hold − pogo push-apart`  (± seating-spring term, which is **undefined** — see below)

and the locked requirement is `net hold ≥ 1.8 N`.

Repo numbers that can be plugged in, and those that cannot:

| Quantity | Value | Source | Role in the equation |
| :---- | :---- | :---- | :---- |
| Required net hold | ≥ 1.8 N | Locked (PHASE0 / LOCKS test 5; derived in the public article as 0.0092 kg × 10 × 9.81 × 2) | The **requirement**, not a measured available hold |
| Four #77 mid-stroke springs | 2.354 N ≈ 2.35 N | Catalog, comparable 0914 | Candidate `pogo push-apart` **if** mid stroke is the working stroke and all four are compressed together |
| Four #72 mid-stroke springs at 35 gf | 1.373 N ≈ 1.37 N | 2021 catalog, see path 1 | Same role, lower-force candidate |
| Four #72 mid-stroke springs at 45 gf | 1.765 N ≈ 1.77 N | Low-force announcement (0933/0992 only) | Same role; conflicts with the 35 gf catalog figure |
| Seating springs | 5.00 N total | Locked | **Direction undefined.** The repo says they "keep the faces seated during mating." Whether that 5.00 N adds to hold against separation, subtracts from it, or is already seated before the pull, is not stated. Not entered in the equation. |
| Snap at 0.5 mm on mild steel | 34.6 N (sim) | Locked sim bar | **Not** available hold at working stroke. Different gap, different test, different target. Not used here. |
| Data-pogo force | TBD | No Phase 0 PN | Not entered |
| Available axial hold at working stroke (magnet + sliding pin, mated) | **TBD** | No measured or specified value in the repo | The missing term |

Under the simple model, ignoring the undefined seating-spring term and any data-pogo force:

- With 2.35 N of #77 push, available hold would have to be **≥ 1.8 + 2.35 = 4.15 N** for the net to clear the locked bar.
- With 1.37 N of catalog #72 / 35 gf push, available hold would have to be **≥ 1.8 + 1.37 = 3.17 N**.
- With 1.77 N of announcement #72 / 45 gf push, available hold would have to be **≥ 1.8 + 1.77 = 3.57 N**.

Those 4.15 / 3.17 / 3.57 N figures are **implied arithmetic under an unvalidated model**, not new bars, and not a change to 1.8 N. Working stroke vs mid stroke is **TBD**, so the catalog mid-stroke force may not be the force at the actual wipe.

### Bench (PROPOSED)

Measure the actual release / separation force of the mated 20 mm face **with the pins at working stroke** (working stroke itself is **TBD**: the Phase 0 wipe is 0.30–0.50 mm for the data ring and ≥ 0.5 mm for the proposed power pins, which is not the same as the 0914 mid stroke of 1.14 mm). Use the fixture and gauge in §3.

Record, as a minimum:

- Separation force, article as-built (seating springs + latch / magnet + whatever contacts are fitted), pins at working stroke.
- The same measurement with the four proposed power pins fitted vs a no-power-pin control, if a control article is available.
- Per-pin power-pin spring force at working stroke (§2), so the bench can compare a measured push-apart increment to the 2.35 N catalog mid-stroke figure.

**Margin (PROPOSED, not a lock):** pass if the measured net hold (separation force at working stroke, after the power pins are fitted) is still ≥ 1.8 N. If the net push-apart from the power pins reduces hold below that bar, do **not** silently change 1.8 N. The decided route is a lower-force spring, not a new retention bar.

### Decided route: lower-force power-pin springs

**Decision (2026-11-28, Decided by Craig Ralls):** path 1 — qualify a lower-force power-pin spring. The locked ≥ 1.8 N bar stays. **Which part remains open.**

1. **Qualify a lower-force power-pin spring (PROPOSED, part number pending).** Target remains about **30–40 gf per pin** at mid / working stroke (~0.29–0.39 N each, ~1.18–1.57 N for four).

   **What is published and in-band, but not selected:** Mill-Max spring **#72** is listed at **35 gf mid-stroke** (15 gf initial, 0.7 mm mid / 1.4 mm max stroke) on the through-hole 0906 / 0930 family, **2 A continuous / 3 A peak**, 1.07 mm plunger diameter, catalog pad 1.83 mm (so 2.5 mm pair pitch is geometrically possible, same argument as the 0914 comparable). Source: Mill-Max 2021 catalog [`023M-028M`](https://www.mill-max.com/sites/default/files/external/catalog/2021-02/023M-028M.pdf) pp. 24–25 (curl 200 on 2026-11-28). A listed orderable example is `0906-1-15-20-72-14-11-0` (catalog order code `0906-X-15-20-7X`; [product page](https://www.mill-max.com/products/discrete-spring-loaded-pins/spring-loaded-pin-with-standard-tail/0906/0906-1-15-20-72-14-11-0), curl 200). Four pins at the catalog 35 gf figure: `4 × 35 gf × 9.80665e-3 = 1.373 N` ≈ **1.37 N**, which would sit under 1.8 N as a simple sum. **This example is not a selected PN.** See the PRE-ORDER GATE above: the 35 gf catalog figure is contradicted by the 45 gf announcement, and must be confirmed with Mill-Max in writing before any selection or order.

   **What is not a match, and conflicts:**
   - **No #72 (or any 30–40 gf spring) is listed for the 0914 body.** The catalog shows `0914-X-15-20-77-14-11-0` only. Do not invent an `0914-…-72` PN. Moving to `0906-1-…-72` is a different body and stroke (mounting hole 0.51 mm vs 0.74 mm on the 0914; both are still not a 1.10 mm face-plate hole; face-plate mounting remains TBD).
   - Mill-Max's [low-force announcement](https://www.mill-max.com/products/new/introducing-low-force-spring-options-for-high-reliability-spring-loaded-interconnects) (curl 200) quotes **#72 at 45 gf** vs #75 at 60 gf on solder-cup `0933-0-15-20-72-14-11-0` and crimp `0992-0-15-20-72-14-11-0`. 45 gf × 4 ≈ 1.77 N, still under 1.8 N but above the 30–40 gf target, and those PNs are wire-termination parts, not a through-hole standard tail. The 45 gf figure **conflicts** with the catalog's 35 gf for #72. Both figures are cited; the catalog 35 gf is the one in the 30–40 gf band.
   - Harwin `P70-6000045R` is 0.39 N ± 0.09 N (~40 gf) at 2.10 mm working height ([C056 P70 spec](https://content.harwin.com/asset/b89796d6-7f19-4a62-b14a-d218b6d40238/C056-C056XX-Component-Specification-Pogo-Pins-P70-Series.pdf), curl 200) but is rated only **1 A**, which misses the ≥ 1.25 A operating cap. Head Ø0.60 mm. Not a candidate for the power pins.
   - Data-pogo force remains **TBD** (no Phase 0 PN).

*Historical note (not chosen).* Path 2 was to raise the locked ≥ 1.8 N bar, with written justification (measured net hold and pogo push-apart at working stroke; why the first-principles 0.0092 kg × 10 g × 2 derivation would no longer be the right gate; the new bar and its derivation; a re-check of insertion ≤ 5 N). **Not chosen** on 2026-11-28 (Decided by Craig Ralls). The 1.8 N bar stays; the route is lower-force springs.

### Pass / fail (retention)

| Check | Limit | Status | Result |
| :---- | :---- | :---- | :---- |
| Locked release / retention | ≥ 1.8 N | **Locked** (unchanged) | fail if measured separation force, pins at working stroke, is < 1.8 N |
| Catalog mid-stroke sum, four #77 springs | ~2.35 N vs 1.8 N | Flag only (open definition) | 2.35 N > 1.8 N as a simple opposing sum; not a bench fail by itself |
| Measured power-pin push-apart at working stroke | Report vs 2.35 N catalog and vs 1.8 N bar | **PROPOSED** | TBD (no measurement yet) |
| Lower-force variant (decided route; PN pending) | ~30–40 gf/pin; catalog #72 at 35 gf on `0906-1-15-20-72-14-11-0` is an in-band published example (~1.37 N for four), not a selected PN; 0914+#72 does not exist | **PROPOSED**; pre-order gate: confirm #72 mid-stroke force with Mill-Max in writing (35 gf vs 45 gf) | fail if a selected variant is above the agreed target, or if a part is selected or ordered on a contradicted force figure |
| Raised retention bar (path 2) | — | **Not chosen** (2026-11-28, Decided by Craig Ralls). Historical only. 1.8 N stays. | — |

---

## 2. Insertion verification

Insertion force is already defined in [`PHASE0.md`](PHASE0.md) / [`LOCKS.md`](LOCKS.md): the **peak** force measured during mating (the maximum of a force-displacement trace over the stroke), not the arithmetic sum of every pin's rated spring force. The locked bar is **≤ 5 N**. That definition does not, by itself, prove the peak stays ≤ 5 N with the four proposed power pins. This section is the verification.

### Fixture and window (PROPOSED procedure; locked window)

An instrumented mating fixture records the force-displacement trace for the **full 10-contact face** (six data + four proposed power) inside the locked T1 window: **≤ 2.5 mm** lateral and **±7°** angular ([`PHASE0.md`](PHASE0.md) success test 2). [`LOCKS.md`](LOCKS.md) Phase 0 test 2 states the same lateral and insertion bars (≤ 2.5 mm, insertion ≤ 5 N) but does not itself list the angular window; the ±7° figure is carried by PHASE0 success test 2. This file does not add the angle to LOCKS. Official PHASE0 wording is **±7°** (the same window previously written here as ≤ 7°).

Conditions, at least:

- Nominal 0 mm / 0°.
- Corner cases at the edge of the locked window (the exact corner set is **TBD**; include the extremes of lateral and angle, and a combined corner, once the fixture's travel is known).

The 5.00 N seating springs stay; they are a separate locked figure, not an insertion-force summand.

### Per-pin spring force

Measure each contact's spring force individually at working stroke (six data + four power). Working stroke **TBD**, as in §1.

- Power pins: compare to the catalog figure for the fitted spring — **60 gf** mid stroke for #77 (comparable 0914), or **35 gf** mid stroke for #72 if the lower-force path is fitted (catalog; 45 gf announcement conflict is flagged in §1). Mid stroke and working stroke may differ; report both if both are taken.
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

This is the procedure for verifying locked insertion ≤ 5 N (T1 window) and locked retention ≥ 1.8 N on a bench. It is **PROPOSED**. It adds no locked bar. Example instruments are examples, not required part numbers.

Until this protocol is run on hardware, or an FEA / mating-force model is produced, both results stay **UNVERIFIED**. A completed protocol (or a documented model) is what it takes to mark them verified. This section does not itself mark them verified.

### Equipment

- **Force gauge / load cell**, resolution **≤ 0.01 N** (**PROPOSED**; 0.01 N is 2% of the 0.5 N gap between 2.35 N and 1.8 N, and 0.2% of the 5 N insertion bar). Calibrated, with a current calibration date in the record. A gauge that cannot resolve 0.01 N is **TBD** as a substitute, not assumed to be good enough.
  - Example (not required): Mark-10 Series 5. Official page [mark-10.com Series 5](https://mark-10.com/products/force-gauges/series-5/) and [Series 5 datasheet](https://res.cloudinary.com/iwh/image/upload/q_auto,g_center/assets/1/26/Documents/Mark-10/series5_datasheet.pdf) (both curl 200 on 2026-11-28). Capacity × resolution from that datasheet: **M5-10** is 50 N × **0.01 N** (covers the 5 N insertion bar, the 1.8 N retention bar, and the 34.6 N snap bar on one gauge); **M5-5** is 25 N × **0.005 N** (tighter resolution; covers insertion and retention, not the 34.6 N snap). Accuracy ±0.1% of full scale; sampling rate 7,000 Hz. USB / RS-232 output for a trace.
- **Motorized tension/compression test stand** that can drive a controlled axial stroke and record force against displacement (or force against time with a known speed). Peak extraction must come from a recorded trace, not from a single guessed point.
  - Example (not required): Mark-10 **F105 / F305 / F505 / F505H** EasyMESUR family, [product page](https://mark-10.com/products/motorized-force-testers/series-f-easymesur/f105-f305-f505-f505h-em/) (curl 200 on 2026-11-28). The same page's predecessor, the ESM303, is discontinued; its [legacy page](https://mark-10.com/products/legacy-products/esm303/) and [datasheet](https://www.mark-10.com/downloads/product-downloads/DataSheetESM303.pdf) remain up (curl 200) and quote travel resolution 0.02 mm. Either a current F-series stand or another motorized stand that can log force vs travel is acceptable. A stand model is not a lock.
- **Instrumented mating fixture** on the stand: the 20 mm article against a face partner or fixture plate with mating receptacles for the six data contacts and the four proposed power pins (see [`dittobot/TEST_RIG.md`](dittobot/TEST_RIG.md)). Pulse bank never on any face contact.
- **XY + tilt alignment stage** that can place the article at 0/0 and at the locked T1 extremes (≤ 2.5 mm lateral, ±7° angular, per PHASE0 success test 2). Stage resolution **TBD** (must be fine enough to hold the article inside the window). No specific stage PN is cited.

Approach speeds already written in HARDWARE_MAPPING / Phase 1 (creep 0.05 m/s over the last 3 mm, abort 0.25 m/s) are approach figures, not force-stand requirements and not new bars. Record the stand speed actually used. A constant low speed, stated in the record, is **PROPOSED**.

### Procedure (step by step)

1. Record gauge identity, stand identity, fixture identity, and the gauge calibration date. Confirm resolution ≤ 0.01 N (or record a TBD substitute and do not treat it as equivalent).
2. Fit the contacts that belong in the condition (full 10-contact face for the insertion sign-off; a no-power-pin control is useful for the retention comparison). Note working-stroke intent (TBD vs catalog mid stroke).
3. Mount the article and the partner on the stand. Set the XY + tilt stage to the condition (start with 0 mm / 0°).
4. Zero force. Set a displacement origin at a defined pre-contact gap (the exact gap is **PROPOSED / TBD**; record it; keep it the same across repeats).
5. Approach on the stand at the recorded constant speed until the faces are seated for the insertion stroke (through chamfer/ridge capture and pogo wipe to the intended working stroke). Do not enable the pulse bank. Latch-pin hard-lock may be a separate stroke; say in the record whether the trace includes hard-lock or stops at soft-dock seating.
6. **Data capture:** record a force-displacement trace F(x) over the full stroke (or F(t) plus stand speed, from which x is computed). Sampling should be fast enough to catch the peak (the Series 5 example is 7,000 Hz; a required rate is **TBD**, but a single end-point reading is not a trace).
7. **Peak extraction:** insertion force for that trial is `max(F)` over the captured stroke. That is the value compared with the locked ≤ 5 N bar. Do not substitute a sum of rated spring forces.
8. For retention, from the seated / working-stroke position, reverse the stand and record the separation / pull-apart force at working stroke (and the full retract trace). The locked ≥ 1.8 N bar is applied to that measured separation force, pins at working stroke, as in §1.
9. Retract fully, inspect for obvious pin or spring damage, and repeat. **≥ 10 insertions per condition** (**PROPOSED** sample size).
10. Repeat steps 3–9 at the agreed corner set inside the locked T1 window (≤ 2.5 mm lateral, ±7° angular, per PHASE0 success test 2). The exact corner set is **TBD**; include the extremes of lateral and of angle, and a combined corner, once the fixture's travel is known.
11. Separately, measure each contact's spring force at working stroke (six data + four power), as in §2.

### Conditions and environment

- Conditions: 0/0 nominal, plus the agreed corner set, full 10-contact face.
- **21 °C** room temperature unless a thermal chamber is available. If a chamber is used, record the actual temperature. An elevated-temperature insertion / retention matrix is **TBD** and is not required by this file. (The locked 60 °C snap check is a different test; do not reuse it as an insertion bar.)
- Working stroke, wipe, contacts fitted, and stand speed must be in the record.

### Reporting format

For every condition, report **mean, maximum, and standard deviation** of:

- Peak insertion force (N), i.e. max(F) on each trace.
- Separation / retention force at working stroke (N).
- Per-pin spring force at working stroke (N or gf), data and power, individually.

Also report the sum-vs-peak comparison in §2, the raw traces (or a pointer to them), fixture / gauge / stand identity and calibration date, temperature, stand speed, displacement origin, and sample size.

Credit follows the measurement. Catalog and simulation numbers are the bar or the comparison, not the credit. Fill [`MEASUREMENT_CARD.md`](MEASUREMENT_CARD.md) with the measured peaks and retention values.

### Acceptance and fail path

| Item | Criterion | Status |
| :---- | :---- | :---- |
| Insertion peak, every required condition, T1 window | ≤ 5 N | **Locked** |
| Insertion peak > 5 N | Do **not** change 5 N. Derate the power pins (path 1 in §1, or another author-approved change) and retest before Phase 0 sign-off. | **PROPOSED** path |
| Release / retention, pins at working stroke | ≥ 1.8 N | **Locked** |
| If net push-apart drives hold below 1.8 N | Decided route: lower-force springs (PN pending). Do not raise 1.8 N. Pre-order gate: confirm #72 mid-stroke force with Mill-Max in writing (35 gf catalog vs 45 gf announcement) before selecting or ordering. | **PROPOSED** path (decision 2026-11-28) |
| Per-pin power spring | Compare to the confirmed figure for the fitted spring, once a PN is selected. Catalog #72 = 35 gf and the announcement 45 gf are contradicted until Mill-Max confirms in writing. | **PROPOSED** |
| Per-pin data spring | **TBD** (no PN) | **TBD** |
| Sum vs peak | Reported; used to judge the peak-only definition | **PROPOSED** |
| Sample / temperature / gauge | ≥ 10 insertions per condition; 21 °C unless chambered; gauge ≤ 0.01 N | **PROPOSED** |

No measurement in this file has been taken. Nothing here claims that ≤ 5 N or ≥ 1.8 N has been shown to hold with the four proposed power pins.
