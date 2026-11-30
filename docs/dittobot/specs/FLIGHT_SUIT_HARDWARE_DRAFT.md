# Transforming flight-suit hardware breakdown (draft)

**Status:** draft for review, in the repository. Not a lock. Does not change any locked Phase 0 number.  
**Date:** 2026-11-29 (America/Los_Angeles).  
**Path:** [`docs/dittobot/specs/FLIGHT_SUIT_HARDWARE_DRAFT.md`](FLIGHT_SUIT_HARDWARE_DRAFT.md).  
**Baseline:** this is a repo draft. No file named "Master Notebook" exists in the repository. The baseline is [`LOCKS.md`](../../LOCKS.md), the Phase docs, [`HARDWARE_MAPPING.md`](../../HARDWARE_MAPPING.md), [`DESIGN.md`](../../DESIGN.md), [`POWER_ARCHITECTURE.md`](../POWER_ARCHITECTURE.md), and the related hardware files listed at the end. File paths in backticks in the body are repository-root paths (for example `docs/LOCKS.md`). Markdown links in this file are relative to `docs/dittobot/specs/`.

Paper until measured. Credit follows data. No locked Phase 0 number is changed here.

---

## How to read this draft

- Numbers quoted from the repo are cited with a file path. They are not re-locked by being repeated here.
- **PROPOSED** or **TBD** means the item is not a lock, or is not in the repo at all.
- **UNVERIFIED** is copied from the repo for retention (≥ 1.8 N) and insertion (peak ≤ 5 N) on a ten-contact face, and for related catalog arithmetic.
- Estimates are labeled **estimate**. They are order-of-magnitude engineering checks, not pass bars, and they are not in the repo.
- Ambiguities are flagged instead of guessed.
- No part numbers, specs, or pass bars are invented.
- Adult or sexual functionality is out of scope. This is engineering hardware only.
- No file named "Master Notebook" exists in the repository. The baseline used here is `docs/LOCKS.md`, the Phase docs, `docs/HARDWARE_MAPPING.md`, `docs/DESIGN.md`, `docs/dittobot/POWER_ARCHITECTURE.md`, and the related hardware files listed below.

### Repo phase map (what the repo actually says)

From `docs/dittobot/PHASES.md` and `docs/dittobot/specs/README.md`:

| Phase | Repo definition | Status in repo |
| :-- | :-- | :-- |
| Phase 0 | One 20 mm docking face. `docs/PHASE0.md`. Test plan `DB-P0-FACE-TP-001`. | Locked face and success tests 1–7. No first coupon has been measured (`README.md`). |
| Phase 1 | Two-module dock on the unchanged Phase 0 face protocol, plus scheduled Marble Mode joint work. `docs/PHASE1.md`. Test plan `DB-P1-DOCK-TP-001` (P1-T1…T14). | Proposed / paper only. |
| Phase 2 | Four-module lattice demos (dock, power share, one payload fire, Marble at four-module scale or an explicit deferral). | Proposed / paper only. Defined in `docs/dittobot/PHASES.md`. All P2-T* bars are **TBD, no pass bar set**. |
| Phase 3 | 60–200 module field trial on the locked 25 mm cell and the unchanged Phase 0 face protocol. | Proposed / paper only. The 60–200 range is defined in `PHASES.md`. See the V1.0 note below. All P3-T* bars are **TBD, no pass bar set**. |
| Phase 4 | Post-2040 / V2.0-territory work (1 cm node-density *target*, hierarchical nesting and split-merge as default organization, Marble at scale if earlier results hold, companion as a household-product configuration). | Proposed / paper only. This phase does **not** mint a V2.0 product. All P4-T* bars are **TBD, no pass bar set**. |
| Phase 5+ | **Not defined yet.** (`docs/dittobot/PHASES.md` line “Phase 5+ is not defined yet.”; same statement in `docs/dittobot/specs/README.md`.) | No goals, entry/exit criteria, or test IDs. |

**V1.0 / V2.0 honesty (`docs/dittobot/PHASES.md` Phase 3 and Phase 4 sections):** a brief for Phase 3 called 60–200 modules the “V1.0 industrial range from the original roadmap.” **That range and the label “V1.0 industrial range” were not found as existing roadmap language in the repository.** `docs/LOCKS.md` lists “Node count for a swarm or suit” as explicitly not locked. `PHASES.md` therefore adopts 60–200 as the Phase 3 range defined there, not as a prior lock. Phase 4 is where later “V2.0-territory” work is numbered; `docs/POST_2040_OUTLOOK.md` and `docs/LOCKS.md` both state there is **no V2.0 claim**, and “V2.0 as a product” is not locked. This draft follows that wording.

**Addressed (wording):** `docs/dittobot/specs/flight-suit.md`, `exoskeleton.md`, and the other paper specs that used the same boilerplate previously said the repo defines only Phase 0 and Phase 1, and that “No Phase 2+ document exists.” Those lines now point at `docs/dittobot/PHASES.md` (Phases 0–4; Phase 5+ is not defined yet). This draft uses `PHASES.md` as the phase index.

**Version-ladder vs phase (flag):** Flight Suit Mode is labeled **v5+** in `docs/MODES.md`. `docs/DESIGN.md` §3 says the current baseline is **v4**. v5+ is a version-ladder label, not a numbered phase. The flight-suit paper spec is **phase unassigned**.

---

## 1. The transforming flight suit

### 1.1 What the repo already specifies (paper only)

The suit is a **paper inheritance**, not a current build target.

- `docs/MODES.md` — Flight Suit Mode (v5+): the lattice forms a wearable full-body shell around a human payload (torso, limbs, helmet volume). Variable density: denser at joints, shoulders, hips, and primary load paths; lighter panels elsewhere. Axial pin + detent carry the suit’s own weight and acceleration loads. A soft inner clearance or optional compliant layer protects the wearer. The suit can collapse back into a dense transport brick using the inward-compaction path in `docs/POST_2040_OUTLOOK.md`.
- Propulsion, in that same paper: dedicated thruster, ducted-fan, or high-thrust module cells dock into the back, palms, and boot soles. Shared power bus with a denser energy-cell zone (torso or backpack). Stabilization on the existing mesh (a few cells carry IMUs; the rest follow).
- Power and thermal, in that same paper: thrusters use a **separate high-power path**. Thermal budget is called the real constraint under sustained thrust; the lattice can form temporary radiator tiles. Structural cells stay on the baseline pulse-only budget.
- Control, in that same paper: wearer intent (IMU, simple gesture, or control app) maps to thrust vector and attitude. Safe-reserve and thermal cutoffs still apply.
- Status, quoted in spirit from `docs/MODES.md` and `docs/dittobot/specs/flight-suit.md`: **paper**. A flight claim requires measured thruster-module cards plus structural-cell cards. Flight is not in the current cell. No flight-specific test IDs exist in the repo. Test gates: **TBD, no pass bar set**.
- The same wearable shell, minus thruster faces, is Pure Exoskeleton / Strength Amplification Mode (`docs/MODES.md`, `docs/dittobot/specs/exoskeleton.md`). The parent calls that a paper intermediate and a useful stepping stone before flight modules exist. Measured structural-cell cards are still the gate.
- `docs/EXTREME_ENVIRONMENTS.md` — Exoskeleton / Flight: inheritance target for v5+ once propulsion faces exist. Same structure/propulsion/reconfiguration story. Requirements inherit baseline potting, pulse-only magnets, Nd disc, and pin hard-lock.
- `docs/PAPER_STATUS.md` lists “Any claim of flight, deep-ocean pressure hull, or rad-hard flight units” under **Still requires hardware**.
- Human-proximate rules from `docs/LOCKS.md` companion gates (these *are* locks, and they apply if a suit is ever built near a person): no companion claim until a filled `docs/MEASUREMENT_CARD.md` exists; **35 N is the human-contact interrupt** (40 N is docked structural shear — they are not the same); **41 °C skin** is the paper contact-temperature cap; **soft safety skin is mandatory** on any human-proximate build; skills/mesh/community hooks cannot override the 35 N interrupt or the coil-fire interlock; pulse bank and face bus stay fixture-side until contacts are covered or isolated; one coil at a time until headroom is measured.

Those mode docs inherit the locked 25 mm cell core unchanged (see §4). They do not retune it.

### 1.2 Materials, actuation, structure, and how a “transform” would work

**Materials and structure that exist on paper today** (two unmixed stacks — do not paste numbers across them; `docs/LOCKS.md`):

- **Phase 0 face (the docking face, not a cube):** 20.00 × 20.00 mm 7075-T6 plate, 1.00 mm nominal (accept 0.80–1.20). NdFeB N52 Ø6.0 × 2–3 mm disc in a Ø8.2 × 4.0 mm pocket; 40-turn 34 AWG coil, ~0.75 Ω cold, DRV8871, release-only, pulse-only, zero hold current. Option A sliding-pin release (single Ø2.0 mm sliding pin; cams deferred). Three hardened-steel latch pins (OD 1.80 mm). Seating springs 5.00 N total (4× non-magnetic). Six data pogos plus four *proposed* Rev C power pins (ten contacts). Face-article mass **9.2 g**. Thermal **< 1.5 K at 0.44 W** pulse-duty. Cycles locked at 2 000 (3 000 is an epoxy-dependent stretch goal). Source: `docs/PHASE0.md`, `docs/LOCKS.md`.
- **25 mm cell (the cell body / lattice node):** 25 mm cube envelope; centered Ø8.2 × 4.0 mm pocket (locked); Nd disc Ø6.0 × 2–3 mm hold; coil around the disc, release-only, sized for I_release (Alnico off this cell); DRV8871, 12 V, pulse-only; axial pin hard-lock; full cavity potting; PTFE lip + face coatings; XIAO RP2040 Plus, 3.3 V; 36–48 V pulse bank (36 V nominal, stay under 45 V abs / DRV8871 absolute maximum). Source: `docs/DESIGN.md`, `docs/LOCKS.md`, `docs/PAPER_STATUS.md`. **25 mm cell mass, battery capacity, and coil turn count are not a filled measurement and are not used as facts here (TBD).** `docs/LOCKS.md` “what to do next” still says: wind parallel AWG 36, count turns, pulse, pull ON/OFF, confirm pin seats, write the measurement card.

**Actuation (current baseline, not the retired EPM face):**

- Soft-dock and zero-power residual hold come from the **Nd disc**.
- The **coil only releases**. Hold current after switch is zero (`docs/LOCKS.md` drive discipline).
- External load, once seated, is carried by the **axial pin hard-lock** (Phase 0: three latch pins; 25 mm: axial pin).
- Phase 0 release is Option A magnet-pull retention via the sliding pin, **≥ 1.8 N** (locked bar; whether a ten-contact face still meets it is **UNVERIFIED** — see §4).
- Firmware still names the DRV8871 inputs `PIN_EPM_IN1` / `PIN_EPM_IN2` on GPIO 0/1 (`firmware/pulse_driver.cpp`, `docs/BOARD_REVISION_SPEC.md` §3.1). That is a **legacy identifier**. The earlier 20 mm **4×EPM** face is **superseded** (`docs/LOCKS.md`). `docs/POST_2040_OUTLOOK.md` still says “hybrid faces (EPM + pin)” and “No change to EPM windings” — leftover wording, flagged, not treated as a return to the 4×EPM face.

**How transformation would work, in repo language (outlook / paper, not demonstrated):**

1. Soft-dock → hard-lock on the Phase 0 20 mm face protocol (the only dock protocol the numbered phases 0–3 are allowed to use).
2. Release selected faces (coil pulse, after power is off — coil-fire interlock), translate or fold neighbors, re-lock.
3. Inward compaction / outward expansion, variable-density zones, hierarchical nesting, and split/merge are **post-2040 outlook** mechanisms in `docs/POST_2040_OUTLOOK.md`. They change occupied volume by packing, nesting, zoning, and node count — **not by shrinking or growing the cells themselves**. Individual envelopes stay 20 mm face / 25 mm cell unless a new lock is written. A 1 cm node density may be targeted in **Phase 4 only**; it is not locked or validated, and it does not unlock the 25 mm cell for Phases 0–3 (`docs/dittobot/PHASES.md`).
4. Marble Mode (collapse a joint, pack and latch, re-expand, then still attempt a dock) is scheduled in Phase 1 (P1-M1…P1-M4, not a Phase 1 start exit) and carried into Phase 2 (P2-T9) and Phase 4 (P4-T4, expected-if). The current Phase 0 face is **rigid and cannot collapse**.

None of that is a flight transformation. It is a lattice reconfiguration story. Fitting it onto a human as a “transforming suit” is still paper.

### 1.3 Power, if a suit were assembled from the current bus

Quoted repo limits (see §4 for citations):

- Face bus **12 V / 1.25 A** continuous per joint (locked soak is 1.25 A for ≥ 10 min, 41 °C skin cap).
- Fast primary: **1.5 A eFuse**. Slow backup: **2 A** polyfuse (headroom, not an operating rating; PN TBD; hold vs trip undefined).
- Polarity **DECIDED**: A = +12 V, B = GND; OUT-A mates the partner’s IN-A.
- **Max 8 modules per tap** at 1.25 A, from `docs/dittobot_power_addendum_v3.txt` §4 (proposed): “Max 8 modules per tap at 1.25 A (8 x 62.5 mV = 0.5 V).”
- The module Li-ion cell runs **only that module’s logic** and must **not** boost onto the 12 V bus unless the design owner decides otherwise (`docs/BOARD_REVISION_SPEC.md` §6, proposed).
- Pulse bank **36–48 V** is for coil release only and is **never on any face contact**.
- Thrusters, in the flight-suit paper, need a **separate high-power path**. That path is not designed, has no PN, no current rating, and no test ID.

**Derived power check (estimate, not a repo figure):** 12 V × 1.25 A = **15 W** per daisy-chain tap at the continuous cap. An 8-module tap cannot legally carry more than that on the inherited bus. Even a generous parallel-tap reading — 200 modules ÷ 8 = 25 taps × 15 W = **375 W** — is only an arithmetic ceiling. It assumes a power-sharing topology that `docs/dittobot/PHASES.md` says is **not yet designed**, and it assumes every chain is fully loaded from a source the repo does not specify. Phase 3 continuity current, duration, and topology are **TBD**.

**Order-of-magnitude flight check (estimate, not a repo figure, not a pass bar):**

- Hovering a roughly 80 kg person requires on the order of **800 N** of thrust just to match weight (T/W = 1), and useful control usually wants T/W well above 1. Electric personal-lift / small eVTOL systems that actually hover a human typically draw **tens to hundreds of kilowatts**, not hundreds of watts. (Public class of machine: backpack or nacelle eVTOL, jet-suit, or heavy lift multicopter — cited only as a scale check.)
- 15 W–375 W on the inherited 12 V / 1.25 A architecture is a **two-to-three-order-of-magnitude** shortfall for human-carrying hover. A “separate high-power path” would have to be a different electrical system, with its own cells, wiring, cooling, and safety, sitting beside the docking bus — not a retune of the locked 1.25 A soak.
- Energy is also a wall. The repo does not publish a 25 mm cell watt-hour figure. Consumer Li-ion pack energy density is typically on the order of **150–250 Wh/kg** (estimate, industry-typical, not a DittoBot measurement). Human hover at many tens of kW lasts **minutes at most** even in purpose-built aircraft. A voxel lattice is worse: structure, connectors, and compute all eat mass that a dedicated pack would use for energy.
- Thermal: the locked skin cap is **41 °C**. The firmware governor trips at 41 °C and clears at 36 °C (`README.md`, `docs/FIRST_ARTICLE.md`, `firmware/pulse_driver.cpp`). Sustained propulsion waste heat is called out in `docs/MODES.md` as the real constraint; radiator-tile behavior is conceptual (`docs/dittobot/specs/flight-suit.md`).

**Coverage / mass check (estimate, not a repo figure):**

- One 25 mm cube has volume 25 × 25 × 25 mm = **15.625 cm³** (geometry only).
- Phase 3’s *maximum* 200 modules is **3.125 L** of cell volume, and **0.125 m²** of single-face area (200 × 25 mm × 25 mm) if each node presents one outer face.
- Adult body surface is typically about **1.7–1.9 m²** (estimate, standard physiology, not in the repo). A 200-module single-layer shell would cover on the order of **~7%** of that area. That is a sparse vest, joint cluster, or backpack lattice, not a full-body flight shell.
- Node count for a swarm or suit is **explicitly not locked** (`docs/LOCKS.md`). A visually continuous suit at 25 mm pitch would need far more than 200 nodes (**estimate**; no repo suit-count exists, and this draft will not invent one as a target).
- The only mass number in the Phase 0 docs is **9.2 g** for the face article, not a populated 25 mm cell. Suit mass is **TBD**.

### 1.4 Honest conclusion on “flight,” and realistic interpretations

**Human-carrying flight is out of reach for a modular-voxel approach in Phases 0–4, and Phase 5+ is not defined.** The paper suit is an inheritance story for v5+ once propulsion faces and structural-cell cards exist. It is not a Phase 0–3 build, and Phase 4 does not add a flight gate.

Realistic interpretations that stay compatible with the baseline (all **PROPOSED** as readings of the lore, not repo deliverables):

1. **Wearable modular exoskeleton or reconfigurable shell (best near-term reading of the paper).** Same full-body-shell language as Flight Suit Mode, minus thrusters, which is already written as Pure Exoskeleton Mode. Early hardware would not be full-body. A Phase 3-scale article (60–200 modules) is more honestly a **joint cluster, spine/hip sash, or backpack lattice** that can re-dock into a transport brick. Load sharing and lock/unlock of posture are the claim to earn, and only after structural-cell cards are filled. Soft safety skin and the 35 N interrupt stay in force.
2. **Glide aid or wingsuit with reconfigurable panels (still ambitious, still not hover).** Rigid or semi-rigid panels that change area or camber by docking/undocking BAR-MOD-like faces, or by Marble-style collapse if that joint is ever demonstrated. This is unpowered glide at best. It still needs structural cards, a human-proximate safety case, and a panel architecture that does not exist. It does not require a high-power propulsion bus. Treat as conceptual until those cards exist.
3. **Tethered or scale-model demonstrator (the only flight-adjacent demo that could even be discussed after a lattice exists).** A small lattice, or a special propulsion *payload* docked on the Phase 0 face, on a tether or as a model that lifts **itself**, not a person. Any such payload would be a new module class (like EX-MOD / BAR-MOD: paper until the face article exists). Thrust, mass, and endurance figures would have to be measured on that payload’s own card. This draft does not invent them.

What this draft will not do: pick a fan, battery, or duct part number; write a hover-time budget; or treat a 12 V / 1.25 A docking bus as a propulsion bus.

---

## 2. The programmable banana

**Not in the repository.** There is no banana, fruit-form, or curved-cluster spec in `main`. Everything in this section is **PROPOSED**.

The banana is best treated as a **small, recognizable cluster or payload** that uses the same Phase 0 face protocol and the locked 25 mm cell core, not as a new physics.

### 2.1 What it could physically be (PROPOSED options)

| Option | What it is | How it would actually be built | Honesty |
| :-- | :-- | :-- | :-- |
| A. Banana-shaped **cluster** of 25 mm cells | A handful of cubes docked into a curved, tapering stack that reads as a banana at arm’s length | Piecewise-linear: each joint is still a flat 20 mm face. A smooth curve is not in the current face geometry. Any special wedge or angle block would be a new part and a new lock discussion. | Fits Phases 1–2 as a form-factor demo if the modules already dock. Count is TBD. |
| B. **Single-module** banana shell | One 25 mm cell (or one Phase 0 face article) inside a banana-shaped non-structural fairing | The fairing is dress, not lattice. The dock face stays the standard 20 mm protocol so it can hang on the tree (§3). | Lowest hardware risk. Does not prove programmable matter by itself. |
| C. Tool-mode / payload banana | A Phase 0-face-compatible payload in a banana envelope, in the same paper family as EX-MOD / BAR-MOD | Drop-in module, mates via the locked face, may carry a simple effector or just identity + power pass-through. | Still paper until the face article exists (`docs/MODES.md` modular-components rule). No payload performance figures should be invented. |

A genderless-face redesign or a non-cubic cell to make a smooth banana is **out of scope** for Phases 0–3 (`docs/PHASE1.md` and `docs/dittobot/PHASES.md` both exclude genderless-face redesign from those phases).

### 2.2 How it would integrate

- **Mechanically:** same soft-dock → 3-pin hard-lock → optional power/data handoff as any other module (`docs/PHASE1.md` sequence, proposed).
- **Electrically:** hangs on a tree tap as a sink on IN-A / IN-B. It must obey the 8-module-per-tap limit, T11 power-out policy (proposed 19% off / 21% on, module cell; cell-voltage→SoC mapping **TBD**), and “cell does not feed the bus.”
- **As a subsystem of the suit:** at most a handheld tool, a training article, or a decorative / identity node on a belt or backpack lattice. It does not provide thrust, structure, or a meaningful energy reserve unless a measured card says so later.
- **As the “trade” object:** a finished, dockable banana that a builder can hang on the tree and undock again is a complete demo of the Phase 0/1 protocol in a memorable shape. That is the honest integration.

No banana-specific test ID, mass, or pass bar is set here.

---

## 3. The programmable banana tree (reward / trade stand)

**Not in the repository.** Everything in this section is **PROPOSED**, mapped onto existing proposed power language where it fits.

Read the tree as a **modular dock, stand, or charging rack** that “grows” bananas by holding and charging them, and that can itself be assembled from DittoBot modules plus a fixture-side supply. The “reward / trade” framing from the public thread is a work exchange: someone builds a banana, and the tree is the place it lives and charges. This draft does not add any other framing.

### 3.1 Physical concept (PROPOSED)

- A vertical or branching stand whose “stems” present standard Phase 0 faces (or fixture plates that mimic them — `docs/dittobot/TEST_RIG.md` already allows a fixture plate as the face partner).
- Each stem is a power-out port: OUT-A / OUT-B toward the hanging banana’s IN-A / IN-B, polarity as decided.
- A trunk or base takes **wired 12 V** (addendum v3: USB-C PD input accept 12 V, or buck from higher, to the 12 V bus — **proposed**). Optional solar is already a **reference** only: 10 × 10 mm cell on a non-dock face, boost to 12 V, OR-ed with wired input; wired wins when present (`docs/dittobot_power_addendum_v3.txt` §5). That is a demonstration detail, not a tree energy budget.
- “Growth” in early phases means **more stems** (more docks), not biological growth. Later outlook language (outward expansion, split/merge, variable density) could make a more literal “growing” tree, but that is Phase 4 territory at the earliest, and still outlook.

### 3.2 Electrical constraints the tree would inherit

- 12 V / 1.25 A continuous per joint; 1.5 A eFuse primary; 2 A polyfuse backup (PN TBD).
- **Max 8 modules per tap.** A tree with many bananas needs **multiple taps** from the base supply, not one long daisy chain past eight hops. Voltage drop in the addendum’s own arithmetic is 8 × 62.5 mV = 0.5 V at 1.25 A (proposed).
- Power-out live only under the T11 policy: proposed **off at 19% SoC, on at 21%**, following the *module’s* Li-ion cell, not the bus. **Flag:** addendum v3 §4 still has a one-line “above 20% / below 20%” wording, while §6 T11 and later docs use 19/21%. This draft uses **19/21%** as the proposed T11 numbers and flags the 20% line as stale wording in the same file.
- Sense still has **no Rev C home** (`docs/PHASE1.md` §4.1). A tree fixture should not pretend Kelvin / presence-sense is assigned.
- Pulse bank never on a face contact. Power applied only after hard-lock (`docs/dittobot/TEST_RIG.md`; firmware `FACE_POWERED` interlock under the Rev C flag).
- The hanging banana’s cell does not boost back onto the tree bus.

### 3.3 Build honesty

A Phase 0/1 tree can be a **bench fixture** with one or two docks and a current-limited 12 V supply — that is essentially the test rig plus a stand. A Phase 2 tree can be a four-module “trunk” that shares power (P2-T4 is exactly a lattice share demo). A Phase 3 tree could be a larger rack, still on the same face protocol, as a tool-mode prototype if the design owner chooses to record it that way (P3-T6). None of those is a product claim.

No tree pass bar, banana count, or charge-time figure is set here.

---

## 4. Ties to the existing DittoBot baseline

Exact repo language, not retuned.

### 4.1 Platform and cell

| Item | Value | Source |
| :-- | :-- | :-- |
| Logic board | Seeed Studio **XIAO RP2040 Plus**, LOCKED in `docs/BOARD_REVISION_SPEC.md` (2026-11-28). Recorded in `docs/LOCKS.md` as a **reference note, not a 19th lock**. Count stays **18**. | `docs/BOARD_REVISION_SPEC.md`, `docs/LOCKS.md`, `README.md` |
| SKU / price as of 2026-11-28 | SKU **100059977**. USD **$4.90** (China / Germany warehouse), USD **$5.99** (United States warehouse). | `docs/BOARD_REVISION_SPEC.md` §1.3 / §4 |
| Outline | 21 × 17.8 mm | same |
| Official operating temperature | **−20 to 70 °C** (product page). Wiki table **−40 to 85 °C** is noted and is **not** the official rating. | same |
| MCU I/O | 3.3 V. The 12 V bus must not go directly into a GPIO. | same; `docs/PHASE0.md` Electrical |
| Cell (BAT+ / BAT−) | **3.7–4.2 V** Li-ion (wiki). **5 V must not be applied to the cell.** The 5 V pad is USB 5 V power in/out (VBUS), not a charger-input synonym. | `docs/BOARD_REVISION_SPEC.md` §1.3, §6 |
| 25 mm envelope | 25 mm cube; pocket **Ø8.2 × 4.0 mm locked** | `docs/DESIGN.md`, `docs/LOCKS.md` |
| 20 mm face | Committed 2026-11-23 (companion gate 9). Do not change face size again without a new lock. | `docs/LOCKS.md`, `docs/PHASE0.md` |
| Two stacks unmixed | Phase 0 20 mm face is not the 25 mm cell. Do not mix numbers. **Exception:** `docs/HARDWARE_MAPPING.md` only. | `docs/LOCKS.md` |
| Current baseline version | **v4** (Nd disc hold, pin, potting, coatings, pulse-only) | `docs/DESIGN.md` §3 |

### 4.2 Actuation, pins, and I/O

| Item | Value | Source |
| :-- | :-- | :-- |
| Hold | Nd disc **Ø6.0 × 2–3 mm**; coil around the disc, **release-only**; Alnico off this cell | `docs/DESIGN.md`, `docs/LOCKS.md` |
| Driver | **DRV8871**, GPIO **0 / 1** (`PIN_EPM_IN1` / `PIN_EPM_IN2` — legacy names) | `docs/BOARD_REVISION_SPEC.md` §3.1, `firmware/pulse_driver.cpp` |
| Drive discipline | Hold current after switch is **zero**. Pulse-duty only. Thermal governor required on the 25 mm cell. Pulse bank under driver abs max. | `docs/LOCKS.md` frozen item 9 |
| Pulse bank | **36–48 V**; 36 V nominal; stay under **45 V abs**. Never on any face contact. Release-coil pulse never crosses the joint. Bank recharge from the bus proposed ≤ 0.25 A, inside the 1.25 A budget. | `docs/LOCKS.md`, `docs/PHASE1.md` §4.2, `docs/dittobot/POWER_ARCHITECTURE.md` |
| Data GPIO | **2–7**; GPIO **5** via **D19** on the Plus. 6→5 data-line face change is **on hold**. | `README.md`, `docs/BOARD_REVISION_SPEC.md` |
| I2C | GPIO **20** (SDA) / **21** (SCL), I2C0, using **`Wire1`**. Optional TMP117 (0x48) and INA219 (0x40), default off. | `docs/BOARD_REVISION_SPEC.md` §3.1. Note: D14 = GPIO 20 SDA, D13 = GPIO 21 SCL. |
| NTC | GPIO **26** (D0 / A0) | same |
| Rev C (flag `-DDITTOBOT_REV_C_POWER`, default **off**) | GPIO **27** `PWR_IN_SENSE`; GPIO **28** `PWR_OUT_EN`; GPIO **13** / D20 `PIN_FUSE_STATUS` (input, polarity and external circuit **TBD**, not used in the power-out policy) | same; `docs/HARDWARE_MAPPING.md` §7 |
| BAT_SENSE / BAT_EN | GPIO **29** battery-voltage ADC only; GPIO **24** `PIN_BAT_EN` define only (firmware does not drive it) | same |
| Contacts | **Six data pogos** plus **four proposed** Rev C power pins = **ten** contacts. Power pins are proposed, not a lock. | `README.md`, `docs/PHASE0.md`, addendum v3 |

### 4.3 Power bus, fusing, polarity, chain limit

| Item | Value | Source |
| :-- | :-- | :-- |
| Bus | **12 V / 1.25 A**. LOCKS records the 12 V / 1.25 A face bus as a **reference note**, not a 19th lock. The soak **1.25 A ≥ 10 min, 41 °C skin cap** *is* locked (Phase 0 test 6). | `docs/LOCKS.md`, `docs/PHASE0.md`, `README.md` |
| Polarity | **DECIDED** (2026-11-28, official): on both IN and OUT pairs, **A = +12 V**, **B = GND**. **OUT-A mates the partner’s IN-A**; OUT-B mates IN-B. Geometry check in addendum v3: published coordinates already satisfy OUT-A = −IN-A, OUT-B = −IN-B. | `docs/dittobot_power_addendum_v3.txt`, `docs/PHASE1.md` §4.1, `docs/dittobot/POWER_ARCHITECTURE.md` |
| Data ground return | Rev C GND pins **IN-B / OUT-B**. Six data-ring pogos are **data only**. | `docs/PHASE1.md` §4.1 |
| Fast primary | **1.5 A eFuse** / load-switch trip; response ≤ 1 ms (**TBD by part**) | `docs/PHASE1.md` §4.2, `docs/BOARD_REVISION_SPEC.md` §3.2 |
| Slow backup | **2 A** auto-reset polyfuse (was 3.0 A; decided 2026-11-28 to match the comparable 0914 pin’s 2 A continuous rating). Headroom above 1.25 A, **not** a 2 A operating rating. PN TBD. Hold vs trip undefined. | same; addendum v3 §3 |
| Coordination (proposed) | 1.25 A continuous < 1.5 A eFuse < 2 A polyfuse ≤ 2 A pin (0914 catalog continuous) | `docs/PHASE1.md` §4.2 |
| Max chain | **Max 8 modules per tap** at 1.25 A (8 × 62.5 mV = 0.5 V) | addendum v3 §4, **proposed** |
| Per-module path | **PROPOSED**: 12 V bus → local 5 V buck toward the Plus 5 V pad. That approach is **unverified and at risk of USB backfeed**; isolation PN **TBD**. Module Li-ion runs only local logic; **no boost onto the 12 V bus** unless later decided. Ideal-diode / reverse-current blocking on PWR_OUT and bus input, PNs TBD. | `docs/BOARD_REVISION_SPEC.md` §6 |
| T11 (proposed) | Power-out **off at 19% SoC**, **on at 21%**. SoC is the **module’s own Li-ion cell** (recommendation recorded; design owner may override). Cell-voltage→SoC mapping **TBD**. | `docs/LOCKS.md` proposed T8–T11; addendum v3 §6; `docs/BOARD_REVISION_SPEC.md` §6 |
| Cell vs bus | The cell never feeds the bus (proposed path, unless later decided). | `docs/BOARD_REVISION_SPEC.md` §6 |
| Sense | **No Rev C home.** Flagged in `docs/PHASE1.md` §4.1. | same |

### 4.4 Forces, thermal, safety, locks, sim status

| Item | Value | Status | Source |
| :-- | :-- | :-- | :-- |
| Paper locks | **18** (9 frozen hardware/stack rules + 9 companion gates) | Locked count | `docs/LOCKS.md`, `README.md` |
| Retention | Magnet-pull **≥ 1.8 N** via Option A sliding pin | **Locked bar**; whether a 10-contact face still meets it is **UNVERIFIED** | `docs/LOCKS.md` test 5; `docs/BENCH_TARGET_SPEC.md`; `docs/PHASE0.md` Capture |
| Insertion | Peak mating force **≤ 5 N** (peak of a force-displacement trace, not the sum of rated spring forces) | **Locked bar**; ten-contact peak is **UNVERIFIED** | same; `docs/LOCKS.md` insertion-force definition (reference note) |
| Catalog conflict on the lower-force route | Comparable 0914 / spring #77 mid-stroke **60 gf**; four pins ≈ **2.35 N** push-apart, which can exceed 1.8 N as a simple sum (arithmetic, not a measurement). Decided route: keep ≥ 1.8 N, use **lower-force power-pin springs**, PN pending. Mill-Max **#72** is listed at **35 gf** mid-stroke in the 2021 catalog and **45 gf** in a low-force announcement. **PRE-ORDER GATE:** confirm with the vendor in writing before selecting a part. `#72` is listed on the 0906 body; the 0914 body has no 30–40 gf spring in the cited catalog. Do not invent an `0914-…-72` PN. A draft inquiry exists in `docs/MILL_MAX_EMAIL_DRAFT.md` and has not been sent from this work. | **UNVERIFIED** / pre-order gate | `docs/BENCH_TARGET_SPEC.md` §1; `docs/dittobot/BILL_OF_MATERIALS.md` |
| Seating springs | **5.00 N** total (4× non-magnetic) | Locked in Phase 0 geometry | `docs/PHASE0.md`, `docs/HARDWARE_MAPPING.md` §3 |
| Snap | **34.6 N** axial at 0.5 mm gap on mild steel | Locked success test 1 (simulated) | `docs/PHASE0.md`, `docs/LOCKS.md` |
| Shear | **≥ 40 N** through pins; simulated **5 028 N** on an earlier 2-pin build | Locked bar / sim figure | same |
| Soft-dock | **≥ 90%** capture at **≤ 2.5 mm** lateral, insertion ≤ 5 N | Locked | same |
| Hard-lock | **≥ 95%** with all three pins seated | Locked | same |
| Cycles | **2 000** dock/undock | Locked | same |
| Thermal soak | 1.25 A ≥ 10 min; **41 °C** skin cap | Locked | same |
| Governor | Trip **41 °C**, clear **36 °C** | Firmware; not a new lock | `README.md`, `docs/FIRST_ARTICLE.md`, `firmware/pulse_driver.cpp` |
| Phase 0 face thermal (paper) | **< 1.5 K** at 0.44 W pulse-duty | Phase 0 key number / first-article table | `docs/PHASE0.md`, `docs/FIRST_ARTICLE.md` |
| Human-contact interrupt | **35 N** (not the 40 N shear bar) | Companion gate | `docs/LOCKS.md` |
| Soft safety skin | Mandatory on any human-proximate build | Companion gate | `docs/LOCKS.md` |
| Monte Carlo (100,000 seeded trials) | T1 99.98%, T2 99.41%, T3 99.30%, T4 99.39%, T5 99.96%, ALL-PASS **98.04%**, 702 T3 fails | Sim bars, not measured credit | `README.md`, `sims/phase0_monte_carlo.py` |
| First coupon | None measured on a bench | Current state | `README.md` |
| Mars sim (not a suit gate) | Scored A path: v2.16, 2,880/2,880, ALL GATES PASS | Sim only | `docs/STATUS.md`, `README.md` |

**EPM note, restated:** do not plan the suit around “EPM pin actuators” as a live architecture. The live actuators are **Nd disc hold, coil release, axial pin hard-lock**, plus the Phase 0 Option A sliding pin. EPM remains only as superseded history and leftover firmware / outlook names.

---

## 5. Engineering constraints vs. the lore vision

| Lore vision | What the repo and physics actually allow | Label |
| :-- | :-- | :-- |
| A transforming flight suit a person wears and flies | Paper v5+ inheritance. Flight is not in the current cell. Human-carrying hover is out of reach on the 12 V / 1.25 A bus and on Phase 0–4 node counts. Needs a separate, still-undesigned high-power path plus measured thruster and structural cards. | Paper vs **estimate** shortfall of orders of magnitude in power |
| Full-body shell around torso, limbs, and helmet | 60–200 modules (Phase 3 range) is a sparse cluster, not full-body coverage at 25 mm (**estimate** ~0.125 m² single-face area at 200 nodes). Suit node count is not locked. | Estimate; node count not locked |
| Variable density; denser at joints | Written as post-2040 variable-density zones and as mode paper. Not a Phase 0–2 mechanism. Phase 4 is the first phase that even targets nesting / zoning as default organization. | Paper / outlook |
| Collapses to a dense transport brick | Inward-compaction outlook. Marble Mode is the scheduled collapsing-joint work, but the current face is rigid. P1-M* is not a Phase 1 start exit; P2-T9 may be deferred. | Outlook; mechanism TBD |
| Thrusters in back, palms, boot soles | Paper only. No thruster module, no high-power path design, no flight test IDs, no pass bars. | Paper; **TBD** |
| Shared bus + dense torso energy zone | Inherited bus is 15 W per 8-module tap at the continuous cap (**derived**). Cell must not boost onto the bus (proposed path). Energy-zone capacity is not specified. | Proposed / estimate |
| IMU mesh stabilization and gesture control | Control-app outline exists (`docs/CONTROL_APP.md`) as an outline, not a suit flight controller. IMU-in-a-few-cells is paper. | Paper |
| Radiator tiles under sustained thrust | Conceptual in the flight-suit spec. Skin cap is 41 °C. | Paper |
| “V1.0 industrial” suit at 60–200 modules | 60–200 is the Phase 3 *field-trial* range, adopted in `PHASES.md`, not a prior industrial lock, and not a suit gate. Phase 3 exits are field payloads, one companion prototype, one tool prototype, and a documented trial — not flight. | Honesty note already in `PHASES.md` |
| V2.0 / Phase 5 suit | Phase 4 is V2.0-*territory* and explicitly does not mint a V2.0 product. Phase 5+ is **not defined**. 1 cm density is a Phase 4 *target* only, and it sits in tension with the outlook statement that cells do not shrink (`PHASES.md` already records this). | Not defined / not locked |
| Programmable banana and banana tree as part of the same matter system | Compatible as **PROPOSED** form-factor and fixture demos on the existing face protocol. Not in the repo. | PROPOSED |
| Wrench-trade: build a banana, get a tree | A process/social wrapper around those demos. Not a hardware spec. | Out of band |
| EPM pin actuators throughout | Superseded. Nd disc + coil release + pin lock is the baseline. | Superseded |
| Retention / insertion already proven for a ten-contact wearable | Bars are locked; ten-contact compliance is **UNVERIFIED**. Mill-Max #72 35 vs 45 gf is a pre-order gate. | UNVERIFIED |
| Wearable safety already cleared | Soft skin, 35 N interrupt, 41 °C cap, and “no companion claim without a filled measurement card” are locks. They are not yet demonstrated on hardware. | Locked rules, unmeasured article |
| Power-sharing lattice as a given | Phase 2 requires a working share *demo*. Architecture, current, duration, and topology are **TBD**. | TBD |

---

## 6. Prioritized build order (Phases 0–5) and gates

Do the hardware in the repo’s phase order. Do not skip gates by writing suit language on top of an unbuilt face. Suit-adjacent work is optional color on top of each phase’s *actual* exits, and is marked **PROPOSED**. Phase 5+ has no repo definition; the last row is a placeholder for later decision, not a secretly defined phase.

### Phase 0 — single-face demonstrator (now)

**Repo goal:** prove one 20 mm docking face in hardware before committing to the 25 mm lattice (`docs/PHASE0.md`). Not a cube, not a swarm, not a suit.

**Gates (locked success tests 1–7):** snap 34.6 N; soft-dock ≥ 90% at ≤ 2.5 mm, insertion peak ≤ 5 N; hard-lock ≥ 95% 3/3 pins; shear ≥ 40 N; release retention ≥ 1.8 N; 1.25 A / 10 min / 41 °C; 2 000 cycles. Monte Carlo / `DB-P0-FACE-TP-001` T1–T5 are a differently numbered subset — always qualify a bare “T3” or “T5” (`docs/PHASE0.md` Success tests).

**Also required before calling ten-contact forces verified:** bench mating-force protocol in `docs/BENCH_TARGET_SPEC.md` §3, or an FEA / mating-force model. Catalog sums are not a substitute. Lower-force spring PN is pending the Mill-Max written confirmation gate.

**Proposed T8–T11** (addendum v3; not locked): in-to-out continuity; 3-module chain 12 V / 1.25 A with Module 3 in ≥ 11.5 V; 2 000 cycles on power contacts; 19/21% power-out hysteresis.

**Suit / banana work in this phase:** none as a deliverable. Optional bench photos of a single face or a dummy banana fairing on a fixture do not count as a mode.

**Exit into Phase 1:** Phase 1 start itself requires inherited P0-T1…T5 pass on both faces (`docs/PHASE1.md` §6.3). The face article does not yet exist as a measured coupon (`README.md`).

### Phase 1 — two modules (after Phase 0 exits)

**Repo goal:** two-module face-to-face dock, one-joint power and data handoff, test plan `DB-P1-DOCK-TP-001`. Marble Mode collapsing joint is a **scheduled** deliverable (P1-M1…P1-M4) but **not** a §6.3 exit. Out of scope: chains of three or more, lattice/swarm, genderless face, companion or V2.0 claims (`docs/PHASE1.md`).

**Gates:** P0-T1…T5 on both faces, and P1-T1…T14 pass. All new Phase 1 values are proposed unless quoted from a lock. Open items remain TBD before test start (`docs/PHASE1.md` §7).

**Suit / banana work (PROPOSED, not a Phase 1 exit):** a two-cell “couple” or a single-module banana shell that docks to a one-port fixture tree. This only has meaning after the joint actually hands off power and data.

### Phase 2 — four-module lattice demos

**Repo goal (`docs/dittobot/PHASES.md`):** four modules docked on the unchanged Phase 0 face protocol; power shared across that lattice (beyond the Phase 1 single-joint handoff); one payload actually fired (EX-MOD discharges or BAR-MOD deploys); Marble joint at four-module scale **or** an explicit written deferral (P2-T9).

**Entry:** Phase 1 complete per §6.3 (P0-T1…T5 and P1-T1…T14). Marble P1-M* is not an entry requirement.

**Gates:** P2-T1…P2-T9. Every threshold is **TBD, no pass bar set**. Not a swarm, not a chain of five or more, not a V2.0 claim. Power-sharing architecture is not yet designed; the phase asks for a demo, not a new invented topology or current rating.

**Suit / banana work (PROPOSED, not a Phase 2 exit):** a four-cell banana cluster (option A) and/or a four-module tree trunk that shares power to one or two docks. A tiny reconfigurable panel (BAR-MOD language, if that payload is the one fired) is more on-mission than any wearable.

### Phase 3 — 60–200 module field trial

**Repo goal:** a 60–200 module lattice in the field, still on the locked 25 mm cell and the Phase 0 face protocol; at least one real payload in field conditions (EX-MOD on an actual fire and/or BAR-MOD on a real breach, under supervision and permits); one *physical* companion-mode prototype and one *physical* tool-mode prototype; one documented field trial, even a backyard SAR drill. No fielded-capability claim until those results are filed.

**Entry:** Phase 2 complete (including P2-T9 or a recorded deferral, carried as context).

**Gates:** P3-T1…P3-T8, all **TBD, no pass bar set**. Companion gates stay in force. Nothing in this phase certifies a companion robot, a fire-suppression product, a fielded SAR system, or a suit.

**Suit / banana work (PROPOSED, and only if it does not rewrite Phase 3 exits):** the honest wearable at this scale is a **patch, sash, joint cluster, or backpack lattice**, plus soft safety skin, not a full-body shell and not flight. A banana tree rack and a set of banana payloads could be recorded as the tool-mode prototype **only if** the design owner chooses that and the article is actually physical (P3-T6). Do not treat 60–200 as a V1.0 industrial suit.

### Phase 4 — post-2040 / V2.0 territory

**Repo goal:** 1 cm node-density *target* (not a lock; 25 mm remains locked for Phases 0–3); hierarchical nesting and split-merge as default organization; Marble at scale *if* Phase 1/2 results hold; companion line taken to a household-product *configuration* (still not a certification). This phase does not mint a V2.0 product by existing.

**Entry:** Phase 3 complete (P3-T1, at least one of P3-T3/T4, P3-T5, P3-T6, P3-T7, P3-T8).

**Gates:** P4-T1…P4-T6, all **TBD, no pass bar set**.

**Suit / banana work (PROPOSED):** denser wearable shells are more plausible *if* the 1 cm target is later measured, but that target is not validated today and does not shrink the 25 mm cell retroactively. Flight is still not a Phase 4 exit. A household “tree” that stores/charges bananas is closer to P4-T5’s companion-product language than a jet suit is — and even that is not a certification.

### Phase 5+ — not defined in the repo

**Repo text, in full:** “Phase 5+ is not defined yet.”

**PROPOSED placeholder only (not gates, not a sneak definition):** if a later decision creates a Phase 5, a flight-adjacent program would still have to start with (a) measured structural-cell cards on a human-proximate lattice, (b) a designed and measured *separate* high-power propulsion path that does not retune the locked 1.25 A docking bus, (c) measured thruster-module cards, (d) a thermal design that respects the 41 °C skin cap or a newly locked cap, and (e) a safety case around the 35 N interrupt and soft skin. Until that phase is actually written in the repo, there is no Phase 5 suit roadmap, no pass bar, and no date.

A tethered or scale-model self-lift demo could be proposed under whatever phase then owns special payloads. It would still need its own measurement card. This draft does not assign it a phase.

---

## 7. TBD, UNVERIFIED, and flagged items

1. **UNVERIFIED:** ten-contact retention still ≥ 1.8 N, and ten-contact peak insertion still ≤ 5 N. Needs `docs/BENCH_TARGET_SPEC.md` §3 or an FEA / mating-force model.
2. **PRE-ORDER GATE / UNVERIFIED:** Mill-Max spring **#72** mid-stroke **35 gf** (2021 catalog) vs **45 gf** (low-force announcement). Confirm in writing before selecting a part. No `0914-…-72` PN. Lower-force route is decided; PN is not.
3. **TBD:** power-pin PN, data-pogo PN and spring force, polyfuse PN, eFuse / load-switch PN, buck PN, ideal-diode / isolation PNs, TVS PN, sense-home pin, fuse-status polarity and external circuit, cell-voltage→SoC curve, 25 mm coil turns (count on the bench), 25 mm cell mass, module battery capacity / watt-hours.
4. **TBD, no pass bar set:** every P2-T*, P3-T*, and P4-T* threshold; flight-suit and exoskeleton test gates; power-share current, duration, and topology; Phase 1 items listed as TBD before test start.
5. **PROPOSED, not locked:** Rev C four power pins and T8–T11; 2 A polyfuse and 1.5 A eFuse as hardware (the *roles* were decided; parts are TBD); max 8 modules per tap; per-module 12 V→5 V path (and that path is unverified / backfeed-risk); T11 following the module cell (design owner may override); banana; banana tree; all suit-adjacent readings in §§1–3 and §§8–10, and the Phase 5 placeholder.
6. **Flag — Phase 5+** is not defined. This draft does not invent it.
7. **Flag — “V1.0 industrial”** was not found as existing roadmap language. 60–200 is a Phase 3 range defined in `PHASES.md`. Node count for a swarm or suit is not locked. Phase 4 does not mint V2.0.
8. **Addressed (wording):** `docs/dittobot/specs/flight-suit.md` and `exoskeleton.md` previously denied that a Phase 2+ document exists. They now point at `docs/dittobot/PHASES.md` and this draft.
9. **Flag — EPM wording:** superseded face vs leftover `PIN_EPM_*` and `POST_2040_OUTLOOK.md` “EPM + pin” / “EPM windings” language.
10. **Flag — addendum v3 §4 “20%”** vs T11 **19/21%**.
11. **Flag — sense has no Rev C home.**
12. **Flag — 1 cm Phase 4 target** vs outlook language that cells do not shrink (already recorded in `PHASES.md`).
13. **Flag — EX-MOD / BAR-MOD “4–8 cm³ node class”** is a volume class, not a 4–8 cm edge; it is smaller than the 25 mm cube’s 15.625 cm³, even though those docs call it compatible (`PHASES.md` Phase 4 node-size note).
14. **Flag — no Master Notebook file** exists in the repo. Baseline is the documents cited above.
15. **Flag — Plus USB-C + cell:** official wiki caution about not connecting Type-C while a battery is connected is written on the standard XIAO and is **unconfirmed for the Plus**. Until verified, do not hot-plug USB-C with a cell attached (`docs/BOARD_REVISION_SPEC.md` §6).
16. **Open measurement gap:** no first coupon, no filled measurement card, no flight or exo claim.

17. **PROPOSED, not locked — §8:** the entire power-handoff architecture (high-C Li-ion / LiPo pack as the thruster energy store, optional supercapacitor transient buffer, compact electric ducted fans, isolated command-only handoff). No part of §8 is a lock.
18. **TBD, no PN, no pass bar — §8:** thruster-pack voltage, chemistry, capacity, C-rate, and PNs; ESC / inverter PNs; EDF / motor PNs; fan count and duct diameter; isolated command-link standard and PNs; HV contactor / electronic-disconnect / backup-fuse PNs (these are *not* the face-bus 1.5 A eFuse and 2 A polyfuse); isolation-monitor PN; pack BMS limits.
19. **TBD, coupled estimates — §8:** all-up mass, disk area, hover power, pack mass, and endurance depend on each other. No figure in §8 is a pass bar. 25 mm cell mass is still unmeasured, so lattice mass is still TBD.
20. **TBD — §8 thermal:** how thruster-pack, ESC, and motor waste heat (estimate: many kilowatts) is rejected without breaking the 41 °C skin cap. The radiator-tile language in `docs/dittobot/specs/flight-suit.md` is conceptual and is not a measured path for this heat load.
21. **TBD — §8 safety:** whether the locked 35 N human-contact interrupt is extended to de-assert thruster enable (proposed in §8, not locked); low-altitude abort vs parachute minimum height (flagged safety gap); fan redundancy and one-fan-out hover capability.
22. **Flag — hover power:** a ~1 kW sustained figure for hovering a person is much too low. The correction, sources, and the gap vs the 375 W bus estimate are in §8. Use the corrected band, not 1 kW.
23. **Flag — Gravity published power:** one event page lists **+1500 bhp / 175 kg** thrust; other coverage uses **1,300 hp**. Those are installed turbine figures, not useful aerodynamic hover power, and they are not a DittoBot lock.
24. **Flag — Jetson kW / kWh:** the official Jetson ONE page does not publish installed kW or battery kWh. Third-party listings of 88 kW and 3.6 kWh are **not used as facts** in §8; official mass, flight-time, and dimension figures are.
25. **Flag — Phase 5+** remains undefined. Human hover is not a repo gate in Phases 0–4. Most of §8 belongs in Phase 4+ / a future Phase 5, if one is ever written.

26. **PROPOSED, not locked — §§9–10:** the FLIGHT / GLIDE / SHELL / DOCK spine and the full mode catalog. The repo has a flight-suit paper, an exoskeleton paper, and a locked Phase 0 dock protocol; it does not lock this four-name taxonomy. Banana, banana tree, and kung-fu / actuation-burst are draft-level, not repo modes.
27. **Flag for Craig — LOCKS.md test 2 vs PHASE0.md soft-dock angle:** LOCKS Phase 0 test 2 still states only the lateral and insertion bars. A *reference note* (not a 19th lock) now cross-references PHASE0 success test 2 for **±7°**. `BENCH_TARGET_SPEC.md` now attributes the angle to PHASE0, not LOCKS. **Open author decision:** should frozen item 2 formally include ±7°? This draft does not add that number to the lock.
28. **Addressed (note, numbers unchanged):** PHASE0 now states that the Capture bullets (lateral ±2.00 mm, angular ±6–7°) are a tighter face-feature / design-target window than the locked soft-dock pass bar (≤ 2.5 mm / ±7°). The numbers themselves are unchanged.
29. **Addressed (label only):** current-doc mentions of 5 028 N are now labelled as a simulation on the earlier 2-pin build, not a 3-pin measurement. 40 N remains the shear test bar. 34.6 N is snap, not shear. 35 N is the human-contact interrupt, not structural. 9.2 g is the Phase 0 20 mm face mass, not the 25 mm cell.
30. **TBD — §9 GLIDE:** aerodynamic skin or fabric cover; cell count / area beyond 0.125 m²; whether a lattice-spar + fabric wing is in scope. 25 mm cubes alone are not a useful airfoil.
31. **TBD — §9 SHELL:** body-scale load-path model; how many faces actually sit in parallel at a joint; load-share fraction; 3-pin measured or simulated shear (do not invent one); moment capacity of the 7.45 mm / 73-155-328° pin set.
32. **TBD — §9 DOCK scaling:** retries and isolation for a 199-dock assembly; assembly-time budget; 25-tap (or equivalent) power topology; 200-node mesh routing. The 90 % / 95 % floors are not a swarm yield model.
33. **Flag — Craig 50–150 kW vs §8 100–160 kW:** reconciled in §9.1. 50 kW is the large-rotor floor, not the worn compact-EDF number; 100–160 kW remains the worn-suit band.
34. **Flag — Marble vs inward compaction:** the repo forbids mixing them. Marble = one voxel changing its volume (Phase 1 scheduled / TBD, current face cannot collapse). Compaction = many modules, same envelope.
35. **Out of scope — §10:** adult / intimate companion listings in `docs/dittobot/COMPANION_TOOL_MODES.md` are not specified here.


---

## 8. Power handoff layer (cell bus to thruster pack)

**Status:** PROPOSED draft section for review. Not a lock. No part numbers and no pass bars are set here.  
**Scope:** the handoff between the inherited DittoBot 12 V cell / docking bus and a *separate* high-power thruster system for the transforming flight suit. This is the path `docs/MODES.md` and `docs/dittobot/specs/flight-suit.md` already call for in paper form; that path was not designed in §§1–7.

Estimates are labeled **estimate**. Ambiguities are flagged. The locked Phase 0 numbers are not changed.

### 8.1 The candidate list mixes two different jobs

The options under review were supercapacitor banks, MXene micro-pseudocapacitors, compact electric ducted fans (EDF), and cold-gas nozzles. Those are not four ways to do the same thing:

| Role | Candidates in the list | What they actually are |
| :-- | :-- | :-- |
| Energy *storage* | Supercapacitor banks; MXene micro-pseudocapacitors | Hold and release electrical energy. They do not make thrust. |
| *Propulsion* | Compact EDFs; cold-gas nozzles | Make thrust. They need a separate energy store (a battery, a capacitor bank, or a pressure tank). |

A complete architecture is a **stack**: storage + conversion + propulsion, plus an isolation layer so that stack never becomes an unofficial retune of the locked 12 V / 1.25 A face bus.

A standard option that was not in the list — a **high-C Li-ion / LiPo pack**, optionally with a small supercapacitor buffer for throttle transients — beats both listed storage options on energy density by a wide margin. It is included honestly and is the storage choice below. Reasons and sources are in §8.4 and §8.12.

### 8.2 Correction: 1 kW is far too low to hover a person

A figure of “roughly 1 kW sustained to hover a person, more to maneuver” is not in the right order of magnitude. One kilowatt is human-powered-helicopter territory: the disk has to be enormous so that a small power can move a large mass of air slowly. Momentum theory makes that size explicit.

Ideal hover power for an actuator disk (standard momentum / actuator-disk result; see e.g. the derivation in [OpenEngineering, Vertical Flight](https://openengineering.ca/aero3002/09-electric-and-vertical-flight/lessons/07-vertical-flight.html)):

\[
P_{\text{ideal}} = \frac{T^{3/2}}{\sqrt{2\rho A}}, \qquad P = \frac{P_{\text{ideal}}}{FM}
\]

where \(T\) is thrust (equal to weight in a steady hover), \(\rho\) is air density, \(A\) is total actuator-disk area, and \(FM\) is the figure of merit (ideal power over real rotor or fan power). NASA air-taxi concepts are typically cited around \(FM = 0.68\)–\(0.74\) ([same source](https://openengineering.ca/aero3002/09-electric-and-vertical-flight/lessons/07-vertical-flight.html)). Electrical input is higher still once inverter, motor, and download / control margin are included.

**1 kW inversion (estimate, sea-level \(\rho = 1.225\,\text{kg/m}^3\)):** a 100 kg all-up mass has weight \(T = 981\,\text{N}\). Holding \(P_{\text{ideal}} = 1\,\text{kW}\) requires \(A \approx 385\,\text{m}^2\), which is a single disk about **22 m** across. With \(FM = 0.70\), the same 1 kW of shaft power needs about **786 m²** (a ~32 m disk). That is a gymnasium-scale rotor, not a suit. A worn or backpack vehicle cannot use that disk area, so it cannot hover a person on 1 kW.

**What real machines use:**

- **Gravity Industries jet suit (demonstrated worn flight).** A 2024 event page lists five to seven microturbines, **+1500 bhp / 175 kg** of thrust, a **27 kg** suit, and a pilot of **no more than 85 kg** ([Pacific Airshow Gold Coast performer page](https://pacificairshowaus.com/2024-performers/gravity-industries-jet-suits)). \(1500\,\text{bhp} = 1.12\,\text{MW}\) installed turbine power. Other coverage uses **1,300 hp** (\(0.97\,\text{MW}\)); the published installed-power figure is not unique, and **both numbers are installed thermal / shaft class, not useful aerodynamic hover power.** Thrust of 175 kgf on an 85+27 = 112 kg all-up mass is a thrust-to-weight of about 1.56, which is a control margin, not a continuous-power rating. [WIRED (Rhett Allain, 2018)](https://www.wired.com/story/how-much-power-does-it-take-to-fly-in-a-real-life-jet-suit/) estimated the *useful* aerodynamic hover power of a similar suit at **~78 kW** (104 hp) for a 90 kg all-up mass and six 10 cm nozzles, or **~116 kW** with arms at 40° from vertical. Demonstrated flights are measured in minutes, not hours: a Gravity pilot interview described flights of about four minutes; the 2024 Dubai race heats were on the order of 90 seconds ([CNN](https://www.cnn.com/2024/03/01/middleeast/dubai-gravity-jet-suit-race-spc-intl)).
- **Jetson ONE (personal electric VTOL, not a worn suit).** Official published figures ([jetson.com/jetson-one](https://jetson.com/jetson-one)): mass including batteries **115 kg**, empty mass **55 kg**, maximum pilot **95 kg**, eight brushless motors, high-discharge Li-ion, dimensions **2700 × 1600 × 1120 mm**, flight time **~20 min**. A company endurance test reported **17.74 km at 60 km/h** out of ground effect (title: 18.5-minute flight; [Jetson, 2024-08-09](https://jetson.com/news/18-and-a-half-minute-flight)). Jetson does **not** officially publish installed kW or battery kWh. Third-party listings of 88 kW and 3.6 kWh are **not treated as facts here**: 3.6 kWh at the hover-power estimates below would not support a ~20-minute claim, so those two numbers are flagged as unverified. A geometric estimate from the official planform (eight rotors fitting a 2.7 m × 1.6 m rectangle, **0.80 m diameter each, not an official rotor size**) gives \(A \approx 4.02\,\text{m}^2\). At a 210 kg max all-up mass (115+95), \(P_{\text{ideal}} \approx 30\,\text{kW}\). With \(FM = 0.70\) and a 15% electrical / download / control margin, **electrical hover is about 45–55 kW (estimate)** at that mass. That is still **~50 times** 1 kW, and it is the *efficient* large-rotor end of the personal-lift spectrum, not a body-worn suit.

**Body-worn compact-EDF cases (estimates, sea level, \(FM = 0.65\) for small fans, +15% electrical and control margin).** Pilot is taken as 80 kg (an assumption, under Gravity’s 85 kg limit). Fan diameters are example geometry, not selected parts.

| Configuration (example geometry) | All-up mass | Disk area | Disk loading | \(P_{\text{ideal}}\) | Electrical hover (estimate) |
| :-- | --: | --: | --: | --: | --: |
| 4× 300 mm EDF | 130 kg | 0.283 m² | 4,510 N/m² | 55 kW | **97 kW** |
| 4× 300 mm EDF | 160 kg | 0.283 m² | 5,550 N/m² | 75 kW | **132 kW** |
| 4× 300 mm EDF | 180 kg | 0.283 m² | 6,250 N/m² | 89 kW | **158 kW** |
| 4× 400 mm EDF | 160 kg | 0.503 m² | 3,120 N/m² | 56 kW | **99 kW** |
| 4× 500 mm EDF | 160 kg | 0.785 m² | 2,000 N/m² | 45 kW | **79 kW** |
| Jetson-class open rotors (0.80 m × 8, geometric estimate) | 210 kg | 4.02 m² | 512 N/m² | 30 kW | **~49 kW** |
| WIRED jet-suit estimate (6× 10 cm, \(FM = 1\), no margin) | 90 kg | 0.047 m² | 18,600 N/m² | 77 kW | 77 kW useful (installed turbine power is much higher) |

The rest of this section uses a **worn-suit reference case (estimate, not a pass bar):** 80 kg pilot + ~80–100 kg of pack, fans, structure, and safety hardware = **about 160–180 kg all-up**, with four compact EDFs in the 300–400 mm class, and **electrical hover in the ~100–160 kW band**. Maneuvering, climb, and hot/high conditions need more. Growing the fans toward 500 mm drops power, but it also stops looking like a close-fitting suit.

**Gap versus the inherited bus (estimate already in §1.3):** 12 V × 1.25 A = 15 W per 8-module chain; 200 modules as 25 parallel taps is an arithmetic ceiling of **375 W**, and that ceiling itself assumes a power-share topology the repo says is not yet designed. Against a 100 kW hover load, **375 W is short by a factor of about 270**. Against 50 kW (large-rotor personal eVTOL) the factor is still ~130. Against Gravity’s installed ~1 MW class, the factor is ~3,000. The cell bus cannot be the thruster supply. That is the whole point of a separate high-power path.

### 8.3 Chosen architecture (PROPOSED)

**Pick:** a high-C Li-ion / LiPo pack as the energy source, an optional small supercapacitor bank used only as a transient / peak-power buffer, electronic speed controllers on a separate high-voltage DC thruster bus, and compact electric ducted fans as the propulsors. The DittoBot lattice is a sensing, control, and shape layer only. The handoff is isolated command and telemetry. The module cells, the 12 V face bus, and the 36–48 V pulse bank do not feed the fans.

This is the most efficient *electric, body-worn* stack among the options reviewed. Li-ion wins the storage comparison on Wh/kg by roughly an order of magnitude over commercial ultracapacitors and over device-level MXene cells; compact EDFs win the propulsion comparison on endurance and propellant mass over cold gas, and they are safer next to a person than open rotors of the same diameter. Details and losers are in §8.12.

**Honesty on a class that was not in the list:** kerosene microturbines (the Gravity jet-suit class) currently beat batteries on worn-suit energy density, because Jet-A is about 43 MJ/kg (~12 kWh/kg) of chemical energy, and even a low thermal efficiency leaves far more useful energy per kilogram than a 150–200 Wh/kg pack. That is why a 27 kg turbine suit can fly for minutes. They are not the pick here: they were not in the candidate set as a storage-plus-conversion option, they dump a large heat and exhaust load next to the locked 41 °C skin cap, and the handoff being specified is an electrical isolation layer next to the cell bus. They remain the only publicly demonstrated worn human-hover class and should not be pretended away.

### 8.4 Energy source and storage (PROPOSED)

**Primary store: high-C Li-ion / LiPo pack.** Pack-level specific energy for commercial lithium packs is typically in the **150–250 Wh/kg** band, with high continuous C-rate packs toward the lower end and energy-optimized packs toward the higher end. Examples, not selected parts: a published U.S.-made 6S pack family lists **225–236.5 Wh/kg** pack-level at 4–5C continuous and 10C pulse ([Valgopak product page](https://www.valgopak.com/products)); high-power pouch cells used for tools and aircraft often land nearer **~180–200 Wh/kg** cell-level when the continuous rate is 10C-class (vendor catalogs vary; no PN is chosen here). For a worn hover pack that may need on the order of 2 kW/kg continuous (100 kW from 50 kg), this section uses a **conservative pack-level working range of 150–180 Wh/kg (estimate)** and an **85% usable** state-of-charge window (estimate, not a BMS limit). Chemistry, cell format, series count, and PNs are **TBD**.

A 50 kg pack in that range stores about 7.5–9.0 kWh gross, or about **6.4–7.7 kWh usable (estimate)**. A 60 kg pack at 180 Wh/kg and 85% usable is about 9.2 kWh. Those are the energy numbers behind the endurance estimates in §8.10.

**Optional buffer: supercapacitors, not the primary store.** A commercial large cell (Maxwell / UCAP 3.0 V 3400 F, BCAP3400 P300) is specified at **8.7–9.1 Wh/kg** gravimetric energy and **9.6–17 kW/kg** usable specific power, with impedance-matched power **20–35 kW/kg** ([Maxwell datasheet](https://maxwell.com/wp-content/uploads/2022/11/3003273-EN.2_DS_3V-3400F-Cell-BCAP3400-P300.pdf)). At 9 Wh/kg, storing 7 kWh would take on the order of **800 kg** of ultracapacitor cells, which is not a suit. As a **2–4 kg (estimate, TBD)** buffer they can supply short throttle spikes and reduce pack C-rate peaks. They are not the energy source.

**MXene micro-pseudocapacitors are not the thruster store.** Device-level MXene pseudocapacitors in a 2025 *Nature Communications* aqueous asymmetric cell are on the order of **~10 Wh/kg** gravimetric ([Nature Communications, 2025, doi:10.1038/s41467-025-63034-9](https://www.nature.com/articles/s41467-025-63034-9)). Some electrode-level lab reports are higher (tens of Wh/kg); those are not pack-qualified flight batteries. **Micro-pseudocapacitors** are typically thin-film or on-chip parts, with energy in the µWh/cm² class — useful for sensors or a trickle buffer, not for kilowatt-hours. Craig’s interest in MXene for kinetic (no-solar) harvest is a reasonable *cell-layer* research item: a later-phase trickle or local logic buffer on the 3.7–4.2 V module cell. It does not close a 100 kW hover gap.

**The module Li-ion cell is not a thruster source.** Repo rule, unchanged: the cell runs that module’s logic and must not boost onto the 12 V bus unless the design owner decides otherwise (`docs/BOARD_REVISION_SPEC.md` §6, proposed). 25 mm cell watt-hours are not a filled measurement (**TBD**). Even a generous reading of 200 module cells would still be the wrong voltage, the wrong interconnect, and the wrong safety model for a thruster pack.

### 8.5 Conversion (PROPOSED; all PNs TBD)

- **Thruster DC bus voltage (TBD, order-of-magnitude only):** 80–160 kW at 12 V would be thousands of amps and is not a serious wiring job. At ~300 V, 100 kW is about 330 A before parallelism. A **200–400 V class** pack-and-bus voltage is the engineering neighborhood for this power; the exact voltage is not chosen and is not a lock. This bus is **not** the repo’s 36–48 V pulse bank.
- **ESCs / inverters:** one per fan, or a dual-redundant arrangement (**TBD**). Current split across motors. Efficiency **TBD**; a working estimate of ~90% inverter and ~90% motor (combined ~80–85% electrical-to-shaft, estimate) is used only to size heat in §8.7.
- **Pack BMS:** over-voltage, under-voltage, over-current, over-temperature, and imbalance limits, all **TBD, no pass bar**.
- **Optional bidirectional DC-DC** between the Li-ion pack and a small supercap buffer, if the buffer is fitted. PN TBD.
- **No DC-DC from the 12 V face bus into the thruster pack, and no boost from a module cell into the thruster pack.**
- **Flight-controller power (PROPOSED):** the controller that arms the ESCs should be supplied from the thruster pack through an isolated, current-limited converter, so a face-bus or lattice fault cannot be the only thing keeping the flight computer alive — and so that converter cannot backfeed the 12 V bus (ideal-diode or equivalent, PN TBD). The lattice modules continue to run on their own 3.7–4.2 V cells.

### 8.6 The handoff layer itself (PROPOSED)

Four electrical islands stay apart. That is the handoff. None of these is a new lock; the first three are already repo rules, restated so the fourth cannot quietly violate them.

| Island | Repo / draft rule | Handoff implication |
| :-- | :-- | :-- |
| Module Li-ion cell, 3.7–4.2 V | Runs that module’s logic only. Must not boost onto the 12 V bus unless the design owner decides otherwise. 5 V must not be applied to the cell. | The cell is not a thruster source. It does not feed the HV pack. |
| 12 V / 1.25 A docking face bus | Locked continuous soak 1.25 A; 1.5 A eFuse fast primary; 2 A polyfuse slow backup (roles decided, PNs TBD); max 8 modules per tap (proposed). Polarity decided: A = +12 V, B = GND. | The face bus is not a thruster source. The 1.5 A / 2 A devices are the wrong scale for a 100 kW pack and must not be reused there. |
| 36–48 V coil pulse bank (36 V nominal, stay under 45 V abs / DRV8871 absolute maximum) | Coil release only. **Never on any face contact.** Power applied only after hard-lock (`docs/dittobot/TEST_RIG.md`; firmware `FACE_POWERED` under the Rev C flag). | The pulse bank is not tied to the thruster pack, is not a fan supply, and still never appears on a face. |
| HV thruster pack and EDF bus (new, TBD voltage) | Not in the repo today. | Separate pack, separate wiring, separate protection, separate cooling. Never on a face contact. Never paralleled with the pulse bank. Never fed by the 12 V bus or a module cell. |

**What may cross the boundary:** isolated command and telemetry only. A practical implementation (PN and standard **TBD**) is an isolated digital link (opto-isolated UART, isolated CAN, or equivalent) from the lattice / flight computer to the ESC and BMS, plus a discrete isolated **ARM** line and a discrete isolated **KILL / ESTOP** line that defaults to off on loss of power or loss of isolation. No shared power rail. If a ground reference is ever required for EMI, it is a single, designed bond with an isolation monitor — not an accidental common negative between face-B and the pack.

**Cells act as sensing, control, and shape only.** In a later wearable, the lattice can command “arm,” “thrust limit,” and “safe off,” can carry IMUs and skin-temperature sensors, and can change geometry. It does not carry hover current.

### 8.7 Thermal management (PROPOSED; estimates)

Electrical hover in the reference band is ~100–160 kW. At a combined inverter-plus-motor efficiency of 80–85% (estimate), **waste heat is on the order of 15–30 kW** during hover. That is a completely different problem from coil-pulse heating on a 12 V / 1.25 A bus.

- The locked firmware governor trips at **41 °C** skin and clears at **36 °C**. Sustained propulsion waste heat cannot be dumped into the soft safety skin or into a 0.125 m² Phase-3 lattice (200 × 25 mm faces; see §1.3). The radiator-tile idea in `docs/dittobot/specs/flight-suit.md` remains conceptual and is not treated as a measured path for a 15 kW+ load.
- **PROPOSED rejection path:** motor and ESC heat go into the EDF airstream; the pack has its own forced-air or liquid loop, physically separated from the skin; the lattice stays on its existing pulse-only thermal budget.
- Pack, ESC, and duct skin-adjacent surface temperatures are **TBD** and must be shown against the 41 °C cap, or a newly locked cap, before any human-proximate hover claim.
- Cold-gas would avoid electrical waste heat and replace it with tank and nozzle thermal/pressure hazards; it is not chosen (see §8.12).

### 8.8 Safety interlocks (PROPOSED extensions of repo philosophy, not new locks)

Reuse the *philosophy* of the face-bus interlocks, not the face-bus part ratings.

- **Fast electronic disconnect plus a slower backup interrupter** on the HV pack, analogous to the 1.5 A eFuse + 2 A polyfuse roles on the face bus. Ratings, PNs, hold vs trip: **TBD**. Do not put the face 1.5 A eFuse on a 300 A bus.
- **Default-off arming.** Thrust enable requires a hard-lock analogue: an arming plug or key, a live isolated ARM line, a healthy isolation monitor, a healthy BMS, and a flight-computer heartbeat. Loss of any one de-asserts ESCs. This is the same spirit as “pulse bank never on a face until hard-lock / `FACE_POWERED`.”
- **35 N human-contact interrupt (locked companion gate) — proposed extension, not locked:** if a suit is human-proximate, that interrupt should also de-assert thruster enable. The 35 N lock itself is not being rewritten here.
- **41 °C skin cap** stays in force. Over-temp on pack, ESC, or skin cuts thrust.
- **Coil-fire interlock stays independent.** A thruster-pack fault must not be able to fire a release coil, and a coil pulse must not be able to close a thruster contactor.
- **Soft safety skin remains mandatory** on any human-proximate build (`docs/LOCKS.md`).
- **Redundancy TBD.** Four fans may not hover after a single fan failure; six or eight would be a design choice, not a claim. Jetson’s official page states it can continue with the loss of one motor; that is a different vehicle with eight open rotors.
- **Flagged safety gap:** a ballistic or personal parachute (Jetson publishes one) has a minimum deployment height. A worn hover a few metres off the deck may be below that height. The abort mode for low-altitude hover is **TBD** and is not solved by naming a parachute.
- Skills, mesh, or companion hooks cannot override these cuts, in the same sense already locked for the 35 N interrupt and the coil-fire interlock.

### 8.9 Mass budget (estimates, not a pass bar)

Reference worn-suit case. Pilot mass is an assumption. Cell mass is unmeasured, so the lattice line is explicitly TBD. Totals are ranges because pack mass, disk area, and hover power are coupled: more mass demands more power, which demands more pack.

| Item | Mass (estimate) | Basis |
| :-- | --: | :-- |
| Pilot | 80 kg | Assumption, under Gravity’s published 85 kg pilot cap. Not a DittoBot figure. |
| High-C Li-ion / LiPo pack | 45–60 kg | 7–9 kWh gross at 150–180 Wh/kg pack-level (estimate; see §8.4). |
| Optional supercap buffer | 2–4 kg | Seconds of peak assist only, at ~9 Wh/kg ([Maxwell 3400 F datasheet](https://maxwell.com/wp-content/uploads/2022/11/3003273-EN.2_DS_3V-3400F-Cell-BCAP3400-P300.pdf)). Omit if not fitted. |
| EDF assemblies (fans, motors, ducts), 4× | 16–24 kg | Order-of-magnitude only. No PN, no measured card. Larger, more efficient fans are heavier. |
| ESCs, HV wiring, contactors, BMS | 3–6 kg | Order-of-magnitude only. |
| Isolation / handoff box, flight computer | 1–2 kg | Order-of-magnitude only. |
| Structure, harness, mounts | 10–15 kg | Order-of-magnitude only. Gravity’s published suit mass is 27 kg including turbines and fuel system, which shows a worn airframe *can* be in this class — on a different powerplant. |
| Pack / ESC thermal hardware | 2–5 kg | Order-of-magnitude only. |
| Safety hardware (breakers, fire suppression, parachute or equivalent) | 3–6 kg | Order-of-magnitude only. Abort path TBD. |
| DittoBot lattice (up to 200 × 25 mm cells) | **TBD** | 25 mm cell mass is not a filled measurement. Coverage is still only ~0.125 m² of single-face area at 200 cells (§1.3). Treat as a vest or backpack cluster, not the mass of a full-body shell. |
| **Suit systems, without pilot** | **~80–120 kg** | Sum of the ranges above, lattice still TBD. |
| **All-up, with 80 kg pilot** | **~160–200 kg** | Use 160–180 kg as the hover-power reference in §8.2; if the build lands heavy, hover power rises with \(m^{3/2}\). |

For comparison only, not as a target: Gravity lists a 27 kg suit; Jetson lists 115 kg including batteries (empty 55 kg) for a large-rotor frame that is not worn like a suit.

### 8.10 Endurance and a plain feasibility statement (estimates)

Usable energy for a 50 kg pack at 150–180 Wh/kg and 85% usable is about **6.4–7.7 kWh**. Hover time in minutes is roughly \(E_{\text{kWh}} / P_{\text{kW}} \times 60\).

| Case (estimate) | Electrical hover | Time on 6.4 kWh | Time on 7.7 kWh |
| :-- | --: | --: | --: |
| 4× 300 mm EDF, 160 kg all-up | 132 kW | **2.9 min** | **3.5 min** |
| 4× 400 mm EDF, 160 kg all-up | 99 kW | **3.9 min** | **4.7 min** |
| 4× 500 mm EDF, 160 kg all-up | 79 kW | **4.9 min** | **5.8 min** |
| Jetson-class large rotors, ~50 kW, 60 kg pack at 180 Wh/kg and 85% (~9.2 kWh) | ~50 kW | — | **~11 min** (this is a frame, not a suit; Jetson publishes ~20 min flight time, including cruise tests, which is a different duty cycle) |

Maneuvering and climb shorten those times. A reserve to land also shortens them.

**Feasibility, stated plainly:** sustained human hover on this electric stack is **feasible only for a few minutes**, as an estimate, and only with a **separate** high-power pack and fans that do not use the 12 V bus. For a body-worn compact-EDF layout in the reference band, plan on about **3–6 minutes** of hover, not a commute, and only if mass and disk area stay in the ranges above. It is **not feasible** from the 15 W / 375 W cell-bus estimates. It is **not feasible** as a long-endurance worn suit on current pack energy density unless the fans become large enough that the vehicle is no longer a close-fitting suit (the Jetson-class end of the table). It is **not** a Phase 0–3 deliverable.

### 8.11 Phase 0–5 integration

Repo phase status is unchanged from the table at the top of this draft. Human hover is not a test gate in Phases 0–4. Phase 5+ is still not defined.

| Phase | What this handoff layer may do | What it may not claim |
| :-- | :-- | :-- |
| Phase 0 | Paper only. Keep the face protocol and interlocks clean. No thruster current on the coupon. | No hover, no pack, no EDF on the Phase 0 face. |
| Phase 1 | Paper, plus at most a bench demo that an isolated digital line from a docked pair can assert and de-assert a dummy enable, with no HV pack. | No two-module “flight.” |
| Phase 2 | A *tethered, sub-scale* fan or dummy load commanded by a four-module lattice, powered from a current-limited bench supply, is a possible payload-fire reading of P2-T* **if** the design owner writes it that way. All P2-T* bars remain TBD. | No free hover, no worn pack, no human-proximate thruster. |
| Phase 3 | 60–200 modules as a control / shape vest or backpack cluster over a dummy, a harness, or a walking exo, still on the locked face protocol. Companion gates stay in force. | 200 modules and 375 W still do not hover a person. No fielded flight suit. |
| Phase 4 (post-2040 / V2.0-territory; does not mint a V2.0 product) | First phase in the current numbering where a *designed and measured* separate HV pack, isolation box, and thruster-module measurement cards could honestly be attempted, if earlier structural-cell cards exist. All P4-T* bars remain TBD. | No product claim, no implied date. |
| Phase 5+ | Still undefined in `docs/dittobot/PHASES.md`. If a later decision creates it, a flight-adjacent program would still need the five conditions already listed in the Phase 5 placeholder in §6: measured structural-cell cards, a measured separate high-power path, measured thruster-module cards, a thermal design that respects the skin cap, and a safety case around the 35 N interrupt and soft skin. | This section does not invent Phase 5 gates, dates, or a V2.0. |

MXene kinetic harvest, if pursued, belongs with the cell / logic layer in late phases, not with the thruster pack.

### 8.12 Comparison table: why the other options lost

Figures are cited or labeled as estimates. They are not pass bars and not selected parts. “Endurance” is hover-class endurance for a person-scale vehicle, not a satellite duty cycle.

| Option | Role | Specific energy | Specific power | Thrust / efficiency / endurance | Why it lost or what it is for |
| :-- | :-- | :-- | :-- | :-- | :-- |
| **High-C Li-ion / LiPo pack (chosen store)** | Storage | **~150–250 Wh/kg** pack-level typical; this section uses **150–180 Wh/kg** as a conservative high-C working range (estimate; [Valgopak](https://www.valgopak.com/products) lists 225–236.5 Wh/kg at 4–5C) | **~1–3 kW/kg** continuous is a plausible pack-level band for high-C packs (estimate, from C-rate × Wh/kg). 100 kW from 50 kg is 2 kW/kg, inside that band | Minutes of hover on a 50–60 kg pack if the fans have enough disk area (§8.10) | **Winner for primary storage.** Best Wh/kg of any electrical option reviewed, and enough W/kg for hover if the pack is large. Still minutes, not hours, in a worn compact-EDF layout. |
| **Supercapacitor bank** | Storage (listed) | **8.7–9.1 Wh/kg** for a Maxwell 3.0 V 3400 F cell ([datasheet](https://maxwell.com/wp-content/uploads/2022/11/3003273-EN.2_DS_3V-3400F-Cell-BCAP3400-P300.pdf)); module figures are often lower | **9.6–17 kW/kg** usable, **20–35 kW/kg** impedance-matched (same datasheet) | Seconds, not minutes, if used as the only store. ~800 kg of cells would be needed to hold ~7 kWh | **Lost as the primary store** on energy density (~20× worse than a conservative Li-ion pack). **Kept as an optional transient buffer** because W/kg is excellent. |
| **MXene micro-pseudocapacitors** | Storage (listed) | Device-level on the order of **~10 Wh/kg** in a 2025 aqueous MXene asymmetric cell ([Nature Communications](https://www.nature.com/articles/s41467-025-63034-9)); some electrode-level lab reports are higher (tens of Wh/kg), not pack-qualified. Micro-devices are µWh/cm²-class | Lab devices can show very high *areal* or pulse power; that does not make a 100 kW, kWh-scale pack | Trickle or sensor-scale endurance, not human hover | **Lost as the thruster store** on energy, maturity, and scale. Still a fair research path for kinetic, no-solar harvest or a tiny buffer on the *cell* layer. |
| **Compact EDF (chosen propulsor)** | Propulsion (listed) | n/a (needs an electrical store) | n/a | Hover efficiency is set mostly by disk area. A duct can improve power loading on the order of ~10–20% versus an open rotor of the *same* diameter (order-of-magnitude from ducted-rotor literature; not a pass bar). Compact worn fans still have high disk loading, so they need **~80–160 kW (estimate)** where a Jetson-class frame needs **~50 kW (estimate)** | **Winner among listed propulsors** for a worn electric suit: reusable, throttleable, shrouded (safer than open blades next to a body), and minutes of endurance when paired with Li-ion. Loses to large open rotors if the vehicle is allowed to become a frame, and loses to turbines on worn-suit energy density. |
| **Cold-gas nozzles** | Propulsion (listed) | The “store” is a pressure tank, not a battery. Nitrogen cold-gas specific impulse is typically **~70 s**, in a broader **45–75 s** cold-gas range ([NASA TM discussion of cold-gas options, 45–75 s](https://ntrs.nasa.gov/api/citations/19970001472/downloads/19970001472.pdf); flight-qualified N2 systems around 70 s are standard in the small-satellite literature) | Thrust is cheap for short pulses; sustained hover is not | Mass flow for hover is \(\dot m = T / (I_{\text{sp}} g)\). For a 160 kg all-up mass and \(I_{\text{sp}} = 73\,\text{s}\), \(\dot m \approx 2.2\,\text{kg/s}\) of nitrogen, or about **66 kg of gas for 30 s** and **132 kg for 60 s**, *before* tank mass (estimate) | **Lost on endurance and tank mass.** A seconds-class hop, not a minutes-class hover, and the tankage is heavier than the Li-ion pack that already only lasts minutes. Fine for attitude jets on a spacecraft; not a person-hover powerplant. |
| **Kerosene microturbines (not in the list; recorded for honesty)** | Propulsion + chemical store | Jet-A / diesel ~43 MJ/kg chemical (~12 kWh/kg). Useful electrical-equivalent energy after thermal losses is still far above 200 Wh/kg | Gravity-class installed power is ~1 MW, useful aerodynamic power ~80–120 kW (WIRED estimate plus arm-angle case) | Public flights last **minutes** (about 4 minutes in one pilot interview; race heats ~90 s), on a **27 kg** suit with 175 kgf thrust | Not chosen, for the reasons in §8.3. Still the only demonstrated worn human-hover class, and it wins on energy per kilogram of fuel. |

### 8.13 Sources used in this section

- Momentum theory / disk loading: [OpenEngineering, Vertical Flight](https://openengineering.ca/aero3002/09-electric-and-vertical-flight/lessons/07-vertical-flight.html).
- Gravity published figures: [Pacific Airshow Gold Coast, Gravity Industries Jet Suits](https://pacificairshowaus.com/2024-performers/gravity-industries-jet-suits); company context at [gravity.co/innovation](https://gravity.co/innovation/). Useful aerodynamic power estimate: [WIRED, Rhett Allain, 2018](https://www.wired.com/story/how-much-power-does-it-take-to-fly-in-a-real-life-jet-suit/). Race-heat duration: [CNN, 2024-03-01](https://www.cnn.com/2024/03/01/middleeast/dubai-gravity-jet-suit-race-spc-intl).
- Jetson official specs: [jetson.com/jetson-one](https://jetson.com/jetson-one). Endurance test: [Jetson, 2024-08-09](https://jetson.com/news/18-and-a-half-minute-flight).
- Ultracapacitor energy / power: [Maxwell BCAP3400 P300 datasheet](https://maxwell.com/wp-content/uploads/2022/11/3003273-EN.2_DS_3V-3400F-Cell-BCAP3400-P300.pdf).
- Example Li-ion pack energy density (not a selected part): [Valgopak packs](https://www.valgopak.com/products).
- MXene device-level energy: [Nature Communications, 2025, 10.1038/s41467-025-63034-9](https://www.nature.com/articles/s41467-025-63034-9).
- Cold-gas \(I_{\text{sp}}\) range: [NASA, Chemical Microthruster Options](https://ntrs.nasa.gov/api/citations/19970001472/downloads/19970001472.pdf).
- Repo rules cited in place: `docs/BOARD_REVISION_SPEC.md` §6, `docs/LOCKS.md`, `docs/dittobot/TEST_RIG.md`, `docs/MODES.md`, `docs/dittobot/specs/flight-suit.md`, `docs/dittobot/PHASES.md`, `firmware/pulse_driver.cpp` as already used in §§1–7.


---

## 9. Core four modes — FLIGHT, GLIDE, SHELL, DOCK

**Status:** PROPOSED organizing spine for review. Not a lock. The repo already has a flight-suit paper, a pure-exoskeleton paper, and a locked Phase 0 dock protocol; it does **not** lock this four-name taxonomy. Other modes in §10 inherit from these four.

Numbers quoted from the repo are cited with a path. Estimates are labeled **estimate**. Ambiguities and doc mismatches are flagged. No part numbers or pass bars are invented. Locked Phase 0 numbers are not changed.

Power figures carried forward from §§1.3 and 8, still estimates where marked: face bus **12 V / 1.25 A** = **15 W** per 8-module chain; **~375 W** arithmetic ceiling at 200 modules / 25 taps (topology not designed). Worn-suit electrical hover in §8 is the **~100–160 kW** band, on a separate HV pack.

### 9.1 FLIGHT (core)

**What it is (PROPOSED):** a worn or backpack vehicle that hovers or translates a person on compact electric ducted fans, with the DittoBot lattice as the sensing / control / shape layer. This is the flight-suit paper in `docs/MODES.md` and `docs/dittobot/specs/flight-suit.md`, plus the §8 pack.

**Hardware used**

- Compact EDF stack and ESCs on a separate HV DC bus (voltage **TBD**, order-of-magnitude 200–400 V class in §8.5; not a lock, no PN).
- High-C Li-ion / LiPo pack as the endurance store (§8.4).
- Optional supercapacitor **burst buffer** for EDF spool-up and throttle transients only, not the energy source (§8.4, §8.12). Commercial ultracapacitor energy is ~9 Wh/kg; the buffer is a 2–4 kg class estimate, **TBD**.
- **Solid-state handoff switch with current limiting (PROPOSED):** this is the HV-side arming / isolation disconnect in §8.5–8.8, with a current limit and a default-off ARM/KILL path. It is **galvanically isolated** from the 12 V cell bus. It is **not** a power feed from the 12 V bus or a module cell into the thruster pack. Repo rule, unchanged: the module cell never feeds the 12 V bus unless the design owner decides otherwise (`docs/BOARD_REVISION_SPEC.md` §6); the 36–48 V pulse bank never appears on a face; the new HV pack never appears on a face and is not paralleled with the pulse bank.
- Lattice cells: IMU / sense / command / shape only. Isolated digital command and telemetry to the flight computer and ESCs.
- Soft safety skin, 35 N interrupt, 41 °C skin cap, and the proposed extension that the 35 N interrupt also de-asserts thrust (§8.8, not locked).

**Power draw vs the bus and vs the §8 pack**

- **Bus:** command, sensing, and occasional coil pulses only. Well inside 15 W/chain and the 375 W ceiling if morphing stays sequential (one coil at a time until headroom is measured, `docs/LOCKS.md`). The bus cannot hover a person.
- **Thruster pack:** electrical hover in the worn compact-EDF reference band is **~100–160 kW** (§8.2), plus more for climb and maneuver. Spool-up transients may exceed the pack’s comfortable continuous C-rate for a short time; that is what the supercap buffer is for.

**Reconciling Craig’s 50–150 kW with the §8 100–160 kW band.** Both can be right for different disk areas; they are not the same vehicle.

- The **~50 kW** floor matches the *large-rotor / personal-eVTOL* end of §8 (Jetson-class open rotors, ~45–55 kW electrical hover estimate at ~210 kg). That is not a close-fitting suit. It is the efficient end of the personal-lift spectrum.
- The **~150 kW** figure sits inside the *worn compact-EDF* band: §8’s table gives **132 kW** at 160 kg with four 300 mm fans, **158 kW** at 180 kg with the same fans, and **99 kW** at 160 kg once the fans grow to 400 mm. 150 kW is a fair mid-to-heavy worn-suit number.
- §8’s **100–160 kW** is the band used for a body-worn compact-EDF layout. It is slightly wider at the top than 150 kW because all-up mass and disk area are coupled: if the pack and structure land heavy, power rises as \(m^{3/2}\).
- For this core mode, use **100–160 kW** as the worn-suit planning band, and treat **50 kW** as a large-rotor floor that only applies if the vehicle is allowed to become a frame, not a suit. Do not plan a compact worn hover on 50 kW.

**Current feasibility:** not feasible as human hover on the current platform. The 15 W / 375 W bus is two to three orders of magnitude short. No thruster-module card and no structural-cell card exist. Flight is paper (`docs/dittobot/specs/flight-suit.md`).

**Phase gate:** most of the real hardware lands in **Phase 4+ / a future Phase 5 placeholder**. Phases 0–5, realistically, deliver:

| Phase | What FLIGHT actually gets |
| :-- | :-- |
| 0 | Nothing that flies. Keep the face and interlocks clean. Paper only. |
| 1 | At most a bench isolated-command demo: a docked pair asserts and de-asserts a dummy enable, no HV pack. |
| 2 | A *tethered, sub-scale* fan or dummy load commanded by a four-module lattice, powered from a current-limited bench supply, only if the design owner writes it as a P2 payload-fire. No free hover. All P2-T* bars TBD. |
| 3 | A 60–200 module vest or backpack cluster as a control / shape layer over a dummy or walking exo. Still **375 W**, still no person-hover. |
| 4 | First numbered phase where a designed and measured separate HV pack, isolation switch, and thruster-module cards could honestly be attempted, if earlier structural-cell cards exist. No date, no V2.0 product, all P4-T* TBD. |
| 5+ | Not defined. If created later, it still needs the five conditions already listed in the Phase 5 placeholder in §6. |

**Mass budget (estimate, from §8.9, not a pass bar):** suit systems **~80–120 kg** plus an assumed 80 kg pilot → all-up **~160–200 kg**. Hover math in §8 used 160–180 kg. Lattice mass is **TBD** (25 mm cell mass is not a filled measurement; do not substitute the Phase 0 20 mm face mass of 9.2 g).

**Single biggest engineering risk:** closing the **power and energy gap** on a body-worn disk area — ~100–160 kW and only a few minutes of hover — without breaking the 41 °C skin cap or the isolation rules.

### 9.2 GLIDE (core)

**What it is (PROPOSED):** lattice panels reconfigure into lifting surfaces so the suit can glide, as distinct from powered hover. The repo’s flight-suit paper does not specify a glide or airfoil mode; this is a new branch of the wearable shell, not a lock.

**Hardware used**

- The same 25 mm cells, Phase 0 face protocol, Nd-disc hold, coil-release, and axial pin hard-lock.
- A body- or backpack-mounted panel that changes shape by docking, undocking, and re-locking faces.
- A **continuous skin or fabric cover** (PROPOSED, not in the repo) if the surface is to be an airfoil rather than a faceted brick wall. Soft safety skin is already mandatory on human-proximate builds; that skin is a contact-safety layer, not automatically an aerodynamic skin.
- No thruster pack is required for a pure glide; a FLIGHT pack can still be fitted for a powered-glide hybrid. That hybrid is Phase 4+ territory, same as FLIGHT.

**Cell geometry and actuation; can 25 mm cubes make a useful airfoil?**

**Short answer: not by themselves, and not at the Phase 3 cell count.** They can form a faceted spar, rib, or panel core. A useful lifting surface needs a skin, and it needs far more area than 200 cells provide.

- **Faceting / roughness.** The cell is a 25 mm cube. A 400 mm chord would have only about 16 cubes along the chord (estimate, example geometry). Leading-edge radius and camber on a real airfoil are a few percent of chord — smaller than one cell. A 25 mm step is an enormous roughness height compared with a wing boundary layer. Bare cubes would trip and separate the flow. A fairing or elastomeric / fabric skin is required; that skin is **TBD** and is not a current cell feature.
- **Area.** Phase 3’s maximum 200 modules present **0.125 m²** of single-face area if each node shows one outer face (§1.3). An 80 kg pilot on 0.125 m² is a wing loading of **640 kg/m²**, or about 6,300 N/m² (**estimate**). For scale: a hang-glider-class loading is on the order of 5–8 kg/m² (an 80 kg pilot on ~15 m²); a small wingsuit-class fabric area is on the order of a couple of square metres, ~40 kg/m² for 80 kg on 2 m² (**estimate**, not a certified vehicle figure). 0.125 m² is the wrong order of magnitude for lofting a person. Getting 2 m² of single-layer cell face needs **3,200** cells; getting 15 m² needs **24,000**. Neither is a Phase 3 60–200 count, and node count for a swarm or suit is not locked (`docs/LOCKS.md`).
- **Glide without area does not exist.** Even a well-skinned 0.125 m² panel is a small control surface or a deployable flap, not a wing. A person-carrying glide still depends on a large fabric or composite surface. The honest early form is a **skinned panel demo**, or a fabric wing with a 25 mm lattice used as a spar or rib, not a wing made of cubes.

**Morphing power vs the bus**

- Shape is **held by the Nd disc and the seated pins**, not by the coil. Hold current after the pulse is zero (`docs/LOCKS.md`, `docs/PHASE0.md`). A locked panel draws only logic power on the module cells and whatever the 12 V bus is asked to share.
- Changing shape is a sequence of release pulses (DRV8871, pulse-only, 36–48 V bank, never on a face) plus redock. **One coil at a time** until headroom is measured. I_release and pulse width are measurement-card fields, not filled; Phase 1’s proposed undock wording uses I_release ≤ 2.4 A, pulse-only (`docs/PHASE1.md` P1-T13), which is not a new Phase 0 lock.
- Electrically, slow sequential morphing is a good match for the 15 W/chain bus. The limiter is geometry and aerodynamics, not a lack of 15 W. Average morph power is an **estimate of brief pulses**, not a continuous actuator budget. No Wh-per-morph figure is invented here.

**Current feasibility:** a small faceted panel that docks into a new shape is conceivable as a later lattice demo. A person-carrying glide on 25 mm cubes is **not** feasible on the current platform or at a 200-cell count.

**Phase gate:** skinned-panel morph demos could be attempted in **Phase 2–3** (four to 200 modules) as paper / TBD tests. A useful lifting surface — skin plus enough area, or a fabric wing with a lattice spar — is **Phase 4+ / placeholder Phase 5**, and may need a cell count the repo has not locked.

**Mass budget:** lattice mass **TBD** (25 mm cell mass unmeasured). Do not use 9.2 g × 200 = 1.84 kg; **9.2 g is the Phase 0 20 mm face module mass** (`docs/PHASE0.md`, `docs/LOCKS.md`), not the 25 mm cell. No thruster pack in a pure-glide reading. Pilot mass is separate. Skin / fabric mass is **TBD**.

**Single biggest engineering risk:** **area and surface quality** — 0.125 m² of 25 mm facets is not an airfoil, and shrinking the cell to get a smoother surface is a Phase 4 1 cm *target* that the outlook also says cells do not shrink (already flagged in §7).

### 9.3 SHELL (core)

**What it is:** a rigid wearable lattice that shares load and holds shape — the repo’s Pure Exoskeleton / Strength Amplification Mode minus thrusters (`docs/MODES.md`, `docs/dittobot/specs/exoskeleton.md`), and the flight-suit shell without the fans. Status in the repo: **paper**. Measured structural-cell cards are the gate. The exo and flight-suit specs previously said no Phase 2+ document exists; they now point at `docs/dittobot/PHASES.md`, which defines Phases 2–4.

**Hardware used**

- 25 mm cells (or the Phase 0 20 mm face on a coupon) with Nd disc Ø6.0 × 2–3 mm hold, coil around the disc (release-only), axial pin hard-lock, 3× hardened-steel latch pins, Option A Ø2.0 mm sliding release pin, 4× non-magnetic seating springs at 5.00 N total (`docs/LOCKS.md`, `docs/PHASE0.md`, `docs/DESIGN.md`).
- Soft safety skin on any human-proximate build. 35 N human-contact interrupt (locked). 41 °C skin cap (locked).
- No HV thruster pack is required for a pure shell. Module cells run logic. The 12 V bus may share power inside the chain-of-8 rule if a topology is ever designed.

**How rigidity is created**

Hold and lock are mechanical, not a continuous motor torque.

1. **Soft-dock:** the Nd disc captures the partner (locked bar: ≥ 90 % at ≤ 2.5 mm lateral, ±7° in `PHASE0.md`; insertion ≤ 5 N). This is a capture step, not the structural path.
2. **Hard-lock:** all three latch pins seat (≥ 95 %). Pins, not the magnet, are the intended shear path (`docs/PHASE0.md` success test 4: shear ≥ 40 N **through the pins** without plate yield).
3. **Hold / retention:** magnet-pull retention ≥ 1.8 N via the Option A sliding pin (locked bar; whether a ten-contact face still meets it is **UNVERIFIED**). Coil current after the pulse is zero. The coil does not clamp the joint in flight or under load.
4. **Release:** a pulse at I_release from the local 36–48 V bank, never on a face, after power is off and the coil-fire interlock is satisfied.

A body-scale lattice is then a graph of these joints. Variable-density zoning (denser at shoulders, hips, and load paths) is paper in `docs/MODES.md` and `docs/dittobot/specs/variable-density-zones.md`.

**Per-face numbers (cite, and do not mix them)**

| Number | What it actually is | Source | Status |
| :-- | :-- | :-- | :-- |
| **40 N** | Docked **structural shear test bar**, through the pins, without plate yield | `docs/LOCKS.md` Phase 0 test 4; `docs/PHASE0.md` success test 4 | Locked bar. **Not** an ultimate-strength claim. |
| **5,028 N** | Simulated shear capacity, **earlier 2-pin build** (~126× the 40 N bar) | `docs/LOCKS.md` test 4; `docs/PHASE0.md` latch / shear rows | Simulation only, and on a **superseded pin count**. The current face has a third pin “for symmetric shear distribution.” There is **no filled 3-pin measured shear**, and no new 3-pin sim number is invented here. |
| **34.6 N** | **Snap**, axial, at 0.5 mm gap on mild steel | `docs/LOCKS.md` test 1; `docs/PHASE0.md` | Locked bar. Not shear. |
| **≥ 1.8 N** | Magnet-pull **retention** via Option A sliding pin | `docs/LOCKS.md` test 5 | Locked bar; ten-contact face **UNVERIFIED**. |
| **≤ 5 N** | Peak **insertion** during mating | `docs/LOCKS.md` test 2 and the insertion-force note | Locked bar; ten-contact face **UNVERIFIED**. |
| **35 N** | **Human-contact interrupt**, not structural shear | `docs/LOCKS.md` companion gates | Locked. “40 N is docked structural shear. They are not the same.” |
| **41 °C** | Paper contact-temperature cap | `docs/LOCKS.md`; firmware governor | Locked. |
| **9.2 g** | Phase 0 **20 mm face module** mass | `docs/PHASE0.md`, `docs/LOCKS.md` | Not the 25 mm cell mass. |

**Load paths: series vs parallel, and faces in series under a body load**

Faces in **series** (a chain of joints along one path, for example shoulder → elbow → wrist) do **not** add strength. The path carries only what the weakest joint can carry, and a longer chain usually means a longer lever arm. Failure of one series face opens the path. “How many faces in series before it fails?” is therefore the wrong stacking question: **one overloaded series face fails the path**, regardless of how many joints sit behind it.

Faces in **parallel** (several independent joints sharing one load, for example a band of modules around a hip) *can* share load, ideally in proportion to their number, if the geometry actually splits the load. Real structures often share unevenly. That share fraction is **TBD**.

Two different ratings must be kept apart in the arithmetic.

**A. Against the 40 N locked shear *bar* (this is a test floor, not a failure load).**
An 80 kg pilot has weight \(T = 80 \times 9.81 = 785\,\text{N}\) (**assumption** on mass, not a repo figure). A single series face, loaded in pure shear at 785 N, is already **19.6×** the 40 N bar. To stay at the 40 N bar under that axial/shear load, with even share and **no** moment and **no** safety factor, you would need \(\lceil 785/40 \rceil = \) **20 faces in parallel** in that load path (**estimate**). A safety factor of 2 would be 40 parallel faces. A body-scale joint (waist, hip, knee) would have to be a wide parallel cluster, not a single module chain, *if* someone mistakenly treated 40 N as capacity. The 40 N figure is the wrong thing to use as ultimate strength; this row only shows how small the *test bar* is relative to body weight.

**B. Against the 5,028 N *simulation* (unverified, earlier 2-pin build).**
785 N of pure shear on one face would be about **0.16** of that simulated number (~6× margin, no safety factor, no moment). Body weight in pure shear would not, by itself, exceed that sim. This is **not** a measured 3-pin rating and is not a pass bar.

**C. Bending / moment is the limiter, not pure shear.**
Latch pins sit on a locked pitch circle: radius **7.45 mm**, angles **73° / 155° / 328°** (`cad/voxel_cell_phase0_20mm.scad`, `docs/PHASE0.md`). Pin-to-pin spans from those coordinates are **9.78 mm, 11.82 mm, and 14.87 mm**. The largest span, used here as the moment arm of a pin couple, is **14.87 mm** (geometry from the locked table, not a new part).

A moment \(M = F \times L\) at a joint appears as a couple \(F_{\text{couple}} \approx M / 14.87\,\text{mm}\). Examples, all **estimates**, not pass bars:

| Load case (example) | Moment | Approx. pin-couple force | vs 40 N bar | vs 5,028 N sim |
| :-- | --: | --: | --: | --: |
| 40 N at 0.25 m (a modest hand load on a forearm-length lever) | 10 N·m | **~670 N** | 17× | 0.13× |
| 80 N at 0.30 m (order-of-magnitude arm weight on a longer lever) | 24 N·m | **~1,600 N** | 40× | 0.32× |
| 200 N at 0.30 m (a serious assist or partial body support through one arm) | 60 N·m | **~4,000 N** | 101× | 0.80× |
| 785 N at 0.25 m (full body weight on a 0.25 m offset, a bad load path) | 196 N·m | **~13,200 N** | 330× | **2.6× over the 2-pin sim** |

So: even if the 5,028 N 2-pin sim were taken at face value, a single series joint in a limb can eat most or all of that margin once bending is included. A body-scale SHELL has to be designed as **short lever arms and many parallel faces in the load path**, with moments checked explicitly. Series count does not buy strength. How many parallel faces a given joint actually gets, and how evenly they share, is **TBD** and needs a structural-cell measurement card plus a load-path model. No FEA of a body-scale lattice is in the repo.

**Power draw:** holding a rigid shell is near-zero coil power. Logic runs on module cells. Bus draw is sharing and sensing, inside 15 W/chain if the chain-of-8 rule is kept. Strength *amplification* as a motorized exo is **not** in the current cell; the pins are locks, not geared actuators. A later powered-assist joint would be new hardware (**TBD**) and would still be capped, in spirit, by the 35 N human-contact interrupt unless a new lock is written.

**Current feasibility:** a two-module rigid dock is the Phase 1 paper protocol, unmeasured. A body-scale load-bearing shell is **not** feasible on unverified face ratings, and is not feasible as a strength-amplifying exo on pulse-only release coils.

**Phase gate:** Phase 0 coupon and shear/retention measurements are the start. Phase 1–2 can prove a short, rigid, unoccupied chain or four-module brick. A wearable vest or joint cluster is a **Phase 3** reading at 60–200 modules, still paper, still not a certified exo. A human-proximate strength-assist shell is **Phase 4+ / placeholder Phase 5**, and only after filled structural-cell cards. Companion gates stay in force.

**Mass budget:** lattice mass **TBD**. No thruster pack in a pure SHELL. Pilot ~80 kg (assumption). Soft skin mass **TBD**. Do not use 9.2 g as the 25 mm cell mass.

**Single biggest engineering risk:** **joint moments on unverified ratings** — treating 40 N or the 5,028 N 2-pin sim as a body-scale capacity, while a forearm-length lever already puts pin-couple forces in the kilonewton class.

### 9.4 DOCK (core)

**What it is:** the cell-to-cell handshake and mechanical protocol that every other mode sits on. This is the one core mode that is actually specified as locked Phase 0 work, still **paper until measured**.

**Hardware used:** the Phase 0 20 mm face (coupon) and, later, the 25 mm cell with the same face protocol; six data pogos; proposed Rev C four power pins; Nd disc, coil release, three latch pins, Option A sliding pin; XIAO RP2040 Plus; 12 V / 1.25 A face bus; 36–48 V pulse bank off-face.

**Phase 0 protocol, checked against `docs/LOCKS.md` and `docs/PHASE0.md`**

The requested set — soft-dock ≥ 90 % at ≤ 2.5 mm / ≤ 7°, hard-lock ≥ 95 %, 40 N shear, 1.25 A × 10 min, 2,000 cycles — is **mostly right**, with these corrections and mismatches:

| Item | Locked wording | Flag |
| :-- | :-- | :-- |
| Soft-dock capture | ≥ 90 % at ≤ 2.5 mm **lateral** | Matches. |
| Soft-dock angle | `PHASE0.md` success test 2 and the soft-dock table: **±7° angular**. `docs/BENCH_TARGET_SPEC.md` §3 writes **≤ 7°** and attributes that window to LOCKS test 2. | **Mismatch:** `docs/LOCKS.md` Phase 0 test 2 says only “≤ 2.5 mm lateral, insertion ≤ 5 N” and **does not mention the angle**. The angle belongs in the Phase 0 success-test text and the bench procedure; it is missing from the frozen LOCKS list. Official wording is **±7°**, which is the same window as ≤ 7° of tilt, not a new bar. |
| Insertion | ≤ 5 N peak during mating | Part of LOCKS test 2 and PHASE0 success test 2. **UNVERIFIED** on a ten-contact face. Omitted from the short list, but locked. |
| Hard-lock | ≥ 95 % **with all three pins seated** | The three-pin condition is part of the lock. |
| Shear | ≥ 40 N through the pins without plate yield; simulated 5,028 N on the **earlier 2-pin build** | 40 N is the bar. 5,028 N is not a measured 3-pin rating. |
| Thermal soak | 1.25 A through the contact bus ≥ 10 min, **41 °C skin cap**, log plate temp | The skin cap is part of the lock. |
| Cycles | **2,000** dock / undock on pins + sliding pin + contacts (locked). 3,000 is an epoxy-dependent **stretch goal**, not the lock | Do not treat 3,000 as the requirement. |
| Snap / release | Snap 34.6 N; retention ≥ 1.8 N | Locked tests 1 and 5, not in the short list, still in force. |
| Capture features vs test window | `PHASE0.md` “Capture” lists lateral **±2.00 mm**, angular **±6–7°**, chamfer 1.00 mm | **Ambiguity:** that feature list is tighter than the ≤ 2.5 mm / ±7° success-test window. Do not silently collapse them into one number. |

None of these locked bars has a filled measurement card. Monte Carlo all-pass is 98.04 % on the face sim (702 T3 fails), which is a simulation, not a bench result.

**Power draw:** during a dock, the face bus is unpowered until hard-lock and the `FACE_POWERED` interlock (`docs/dittobot/TEST_RIG.md`, firmware under the Rev C flag). After power-up, the soak bar is 1.25 A continuous (≥ 10 min in the test). Coil release is a local-bank pulse, off the face. Module logic stays on the 3.7–4.2 V cell.

**Current feasibility:** this is the current program’s real spine, but it is **not yet measured**. A two-module dock is Phase 1 paper (`docs/PHASE1.md`, P1-T1…T14). A 200-module assembly is Phase 3 paper, and power-share topology is not designed.

**Phase gate:** Phase 0 for the single face; Phase 1 for two modules; Phase 2 for four; Phase 3 for 60–200. Each step inherits the unchanged Phase 0 face protocol.

**Mass budget:** one Phase 0 coupon face is listed at **9.2 g**. Two-module and 200-module 25 mm assemblies are **TBD** (cell mass unmeasured). A bench tree / stand is a fixture, mass **TBD**.

**Scaling from 2 to 200 cells**

A connected 200-module assembly has a **minimum of 199 docks** (a tree or a chain). A stiffer lattice uses more faces (two or three engaged faces per module is easy to imagine; the exact count is **TBD**).

The 90 % and 95 % figures are **single-face qualification floors**, not field yields, and not yet measured. If — and this is a sensitivity check, **not** a prediction — those floors were treated as independent per-dock success probabilities, the compound chances of *every* minimum dock succeeding would be:

| Interfaces | Reading | \(0.90^{n}\) (soft-dock floor) | \(0.95^{n}\) (hard-lock floor) |
| :-- | :-- | --: | --: |
| 1 (two modules) | Phase 1 | 0.90 | 0.95 |
| 3 (a 4-module line) | Phase 2-ish | 0.73 | 0.86 |
| 199 (200-module tree) | Phase 3 minimum | **~7.8 × 10⁻¹⁰** | **~3.7 × 10⁻⁵** (about 1 in 27,000) |

So: **if** 95 % were a field per-dock probability, a 200-cell one-shot assembly would almost never come up with every hard-lock seated, and a 90 % soft-dock reading would be hopeless. That is why these numbers must not be used as a swarm yield model.

The honest scaling rule is the other way around. For a 199-dock tree to succeed in one shot with 99 % assembly probability, under the same independence assumption, each dock would need a success probability of about **0.99995** (about 50 ppm failures). Real docks will also be *correlated* (plate flatness, systematic lateral offset, a bad batch of pins), which can make a whole assembly fail together. A workable 200-cell procedure needs retries, isolation of a failed face, and a fixture or sequence that does not depend on 199 first-time captures. None of that has a test ID yet.

**Assembly time:** no dock-duration budget is in the repo. Phase 1 proposes ID exchange complete within 200 ms after power-good (`docs/PHASE1.md` P1-T11), which is the *data* handshake, not the mechanical approach. Approach is specified to creep at 0.05 m/s over the last 3 mm (`docs/HARDWARE_MAPPING.md`, cited from `docs/PHASE1.md`). A serial 199-dock build would be dominated by placement, alignment, retries, and inspection, not by the 200 ms handshake. No total-time figure is invented here; it is **TBD**.

**Chain-of-8 implications.** Max 8 modules per tap at 1.25 A is **proposed** in `docs/dittobot_power_addendum_v3.txt` §4, not a 19th lock. 200 modules need **at least 25 current-limited taps** if every chain is full, or a designed backbone that still respects 1.25 A per daisy-chain. Share topology, continuity current, and duration are **TBD** (`docs/dittobot/PHASES.md`). A single 12 V feed into one corner of a 200-cell suit cannot legally energize the whole lattice on the inherited bus. Failed docks also break a chain: a missed hard-lock in the middle of an 8-module tap isolates everything downstream until it is repaired or rerouted.

**Data / addressing.** Phase 1’s proposed face link is single-wire half-duplex UART at 115 200 baud, 8N1, on pogo 6, ground return on the Rev C GND pins (`docs/PHASE1.md` §5; `docs/dittobot/COMMUNICATION_PROTOCOL.md`). After power-good, nodes exchange `HELLO` / `ID` / `ID_ACK`; the ID is the RP2040 **64-bit flash unique ID**. There is **no required master node**. Through Phase 2, docked links are treated as a **mesh**; the routing algorithm, hop limit, and latency are **TBD**, modeled, not measured. Lattice-scale broadcasts, power-share requests across more than one joint, and lost-node reroute are conceptual. 200 unique IDs are not the problem; 200-node routing and a share protocol are.

**Single biggest engineering risk:** **compound docking reliability plus an undesigned power/data topology** — a 95 % single-face floor does not scale to 199 docks, 25 power taps are not designed, and the face itself is still unmeasured.

### 9.5 Core-four snapshot

| Core mode | Feasible now? | Phase gate | Mass (estimate / TBD) | Single biggest risk |
| :-- | :-- | :-- | :-- | :-- |
| **FLIGHT** | No. Bus is ~270× short of a 100 kW hover. | Sub-scale / tethered in 0–3; real pack and fans in **4+ / placeholder 5** | Systems ~80–120 kg + ~80 kg pilot; all-up ~160–200 kg | Power / energy on a worn disk area |
| **GLIDE** | No person-carrying glide. A small faceted panel only as a later demo. | Panel morph **2–3**; useful lifting surface **4+ / placeholder 5** | Lattice TBD; no 9.2 g substitution; skin TBD | 25 mm faceting and 0.125 m² area |
| **SHELL** | No body-scale load-bearing exo. Two-module rigidity is Phase 1 paper. | Coupon 0; short brick 1–2; vest cluster **3**; human-proximate assist **4+ / placeholder 5** | Lattice TBD + ~80 kg pilot | Joint moments on unverified ratings |
| **DOCK** | Protocol is locked on paper, **unmeasured**. This is the program spine. | Face **0**; two modules **1**; four **2**; 60–200 **3** | 9.2 g (20 mm face only); 25 mm assemblies TBD | Compound yield + undesigned 25-tap topology |

---

## 10. Full operating-mode list (branches of the core four)

**Status:** PROPOSED catalog for review. Not a lock. Repo-backed modes are cited; banana, banana tree, kung-fu burst, and several operational modes are draft-level only. Engineering only. “Kung fu” is treated as a lore name for an actuation burst, not as a weapon and not as a fighting system. Adult or companion-intimate modes listed in `docs/dittobot/COMPANION_TOOL_MODES.md` are **out of scope** here.

Each mode names a **parent core**. Failure modes are the plausible engineering failures, not an exhaustive FMEA.

### 10.1 Flight / hover

- **Parent:** FLIGHT.
- **Hardware:** §8 / §9.1 pack, EDFs, supercap spool-up buffer, isolated solid-state HV switch, lattice as control / sense / shape.
- **Power:** bus = command and pulses only (15 W/chain, 375 W ceiling). Pack = ~100–160 kW worn-suit hover (estimate). Endurance ~3–6 min hover (estimate, §8.10).
- **Now vs gated:** gated. Tethered sub-scale only, Phases 1–3; free human hover Phase 4+ / placeholder 5.
- **Failure modes:** pack undervoltage or overtemp mid-hover; isolation-monitor trip; loss of one fan without enough redundancy; thermal breach of the 41 °C cap; low-altitude abort below parachute minimum (§8.8 gap); command-link loss should default to KILL.

### 10.2 Glide

- **Parent:** GLIDE.
- **Hardware:** morphing panels, proposed aerodynamic skin, optional FLIGHT pack for a hybrid.
- **Power:** hold is near-zero coil power; morph is sequential pulses on the bus. No hover load unless fans are also on.
- **Now vs gated:** gated. Small panel in Phase 2–3; person-carrying glide Phase 4+ and likely well beyond 200 cells, or a fabric wing with a lattice spar.
- **Failure modes:** panel unfolds into a stalling, faceted plate; skin tear; dock opens under aero load (moment, §9.3); insufficient area; morph mid-glide leaves a gap in the surface.

### 10.3 Shell / exoskeleton

- **Parent:** SHELL.
- **Hardware:** §9.3 lattice, pins, magnets, soft skin, 35 N interrupt. No fans required.
- **Power:** hold is free; logic on module cells; bus only if sharing is designed.
- **Now vs gated:** gated as a wearable. Two- to four-module rigid bricks are Phase 1–2 paper. Body-scale Phase 3–5.
- **Failure modes:** pin-couple overload from bending; a single series face opening the load path; 35 N interrupt fighting a “strength” claim; skin or 41 °C breach; unmeasured face accepted as a structural part.

### 10.4 Docking / assembly

- **Parent:** DOCK.
- **Hardware:** Phase 0 face protocol, proposed UART handshake, Rev C power pins (proposed).
- **Power:** unpowered until hard-lock; then ≤ 1.25 A per joint soak; 8-module tap rule.
- **Now vs gated:** **the only core that is locked as current work**, but **unmeasured**. Two-module Phase 1; 200-module Phase 3.
- **Failure modes:** soft-dock miss, hard-lock with a pin not seated, compound yield at scale (§9.4), a failed joint cutting a power chain, ID conflict, data-link errors (P1-T10 is proposed, not measured).

### 10.5 Banana form

- **Parent:** DOCK (form factor). Described in §2 of this draft; **not in the repo**.
- **Hardware:** a small cluster of cells on the existing face, hanging or hand-held, still 8-per-chain, cell not boosting onto a tree bus.
- **Power:** logic on the module cell; charge only through a legal dock to a tree or bench supply, 12 V / 1.25 A, chain-of-8.
- **Now vs gated:** a one- or two-module “banana” is a Phase 0–1 form-factor reading, still paper. Not a product.
- **Failure modes:** same as DOCK; plus people treating it as a toy off the protocol (backfeed, USB-C + cell, 5 V on the cell).

### 10.6 Tree / dock-stand

- **Parent:** DOCK. Described in §3; **not in the repo**.
- **Hardware:** a stand or rack of Phase 0 faces, current-limited 12 V supply, one dock per legal tap or a designed set of taps.
- **Power:** the tree is the source. It must enforce 1.25 A / 8-module rules. The hanging module cell does not boost back onto the tree bus (§3.2).
- **Now vs gated:** a one- or two-dock bench fixture is realistic as a **Phase 0–1 test-rig stand**. A four-module “trunk” is Phase 2 paper. A large rack is Phase 3 paper.
- **Failure modes:** backfeed, an unfused tap, a tree that quietly parallels more than 8 modules on one 1.25 A limiter, polarity errors.

### 10.7 Kung-fu / actuation burst (lore name)

- **Parent:** SHELL (plus DOCK for any re-shape). **Not a repo mode.** The name is lore for a fast skill or reconfiguration burst. It is not a combat system and not a weapon.
- **Hardware:** the existing Nd-disc / pin / coil face only. The DRV8871 path is **pulse-only, release-only**, zero hold current. **One coil at a time** until headroom is measured (`docs/LOCKS.md`). Pulse width and I_release are unmeasured (measurement-card fields; Phase 1 proposes I_release ≤ 2.4 A on undock, not a new Phase 0 lock). Latch travel is 3.0 mm engagement (`docs/PHASE0.md`). This is a lock-and-release mechanism, not a high-rate joint motor.
- **Power:** brief local-bank pulses, not a continuous 15 W actuator budget, and not the HV thruster pack. Skills / mesh hooks **cannot override** the 35 N interrupt or the coil-fire interlock (`docs/LOCKS.md`).
- **Now vs gated:** a single release pulse on a coupon is Phase 0 work, once the article exists. A fast, coordinated, many-joint “burst” is gated: it fights the one-coil-at-a-time rule, unmeasured I_release, and the fact that the coil does not produce a punch or a kick. Instant actuation, in the sense of a martial-arts strike, is **not** something this hardware does. A later powered joint would be new hardware (**TBD**) and would still be human-contact limited.
- **Failure modes:** calling a release pulse a strike; firing a coil while the joint is powered; overlapping coils before headroom is measured; ignoring the 35 N interrupt; thermal governor bypass.

### 10.8 Buff / strength assist

- **Parent:** SHELL. This *is* in the repo: Pure Exoskeleton / Strength Amplification Mode (`docs/MODES.md`, `docs/dittobot/specs/exoskeleton.md`), paper, measured structural-cell cards still the gate.
- **Hardware:** same rigid shell. The current face can **lock** a posture. It cannot multiply force unless a later actuator is added. Any human-proximate assist keeps the 35 N interrupt and soft skin.
- **Power:** posture hold is near-zero coil power. A future assist motor is **TBD** and is not the face bus and not the coil.
- **Now vs gated:** gated. Paper intermediate before flight modules. Wearable assist is Phase 4+ / placeholder 5, after structural cards.
- **Failure modes:** the same moment overload as SHELL; a design that tries to push or hold more than 35 N against a person; mistaking 40 N or 5,028 N for an assist rating.

### 10.9 Marble / pocket

- **Parent:** DOCK, plus a later collapse architecture. **Repo-supported**, with a naming split that must be kept clean.
  - **Marble Mode** (`docs/dittobot/MODES.md`, `docs/dittobot/specs/marble-mode.md`, `docs/PHASE1.md` §6.4): *one* voxel collapses its own occupied volume into a dense packed form and later re-expands to a dockable cell. Scheduled as a Phase 1 deliverable (P1-M1…P1-M4) but **not** a Phase 1 start exit. The current Phase 0 face is **rigid and cannot collapse**. Packing fraction, packed diameter, unfold time, and cycle life are **TBD**.
  - **Inward compaction** (`docs/POST_2040_OUTLOOK.md`, `docs/dittobot/specs/inward-compaction.md`): *many* modules release selected faces and lock into a denser packing, each cell envelope staying 20 mm / 25 mm. The repo explicitly says not to mix this with Marble Mode.
- A “pocket” reading maps to one of those two: a single packed cell (Marble) or a packed brick of many cells (compaction). There is no separate pocket protocol.
- **Hardware:** not the current rigid face, for Marble. Compaction uses ordinary docks plus a release-and-repark sequence.
- **Power:** pulses to release, then ordinary dock soaks once re-locked. No thruster pack.
- **Now vs gated:** not now. Marble is Phase 1 scheduled / TBD, and it cannot be validated until the Phase 0 rigid face lands. Four-module Marble is a Phase 2 item or an explicit deferral; Marble at scale is Phase 4 expected-if. Compaction is outlook / Phase 4 territory.
- **Failure modes:** mixing the two ideas; a collapsed cell that no longer meets soft-dock / hard-lock / shear / cycle gates after re-expansion (already an open question in the Marble spec); pin clocking errors after a fold.

### 10.10 Tethered demo

- **Parent:** FLIGHT (for a fan or dummy thrust load) or DOCK (for a hang-from-the-rig dock). This is the honest early demonstration path already used in §8.11 and §9.1.
- **Hardware:** bench PSU or a current-limited 12 V tap, an isolated command line, a sub-scale fan or dummy load, a mechanical tether or stand. No worn HV pack, no free hover.
- **Power:** the bench supply carries the load. The cell bus stays at 12 V / 1.25 A. The HV side, if present at all, is a bench HV supply behind the same isolation rules.
- **Now vs gated:** **realistic as a bench / Phase 1–2 demo**, once a face coupon and a written test exist. Still not a flight claim.
- **Failure modes:** calling a tethered spin a hover; backfeeding the face bus; dropping isolation “just for the demo.”

### 10.11 Charge / rest

- **Parent:** DOCK (and the tree, §10.6).
- **Hardware:** tree or bench fixture, current-limited 12 V, legal polarity, module cell charged only by a path that does not put 5 V or VBUS on BAT+ (`docs/BOARD_REVISION_SPEC.md` §6). Plus USB-C while a cell is attached is unconfirmed for the Plus (§7 item 15).
- **Power:** 12 V / 1.25 A per tap, 8-module cap. No thruster-pack charging scheme is designed (**TBD** if a later HV pack exists; it would be a separate charger, not the face bus).
- **Now vs gated:** a bench charge stand is **realistic as fixture work** in Phase 0–1. A 200-module rack is Phase 3 paper. HV-pack charging is Phase 4+.
- **Failure modes:** 5 V on the cell, USB-C + cell, backfeed onto the tree, over-tap of a chain, an undesigned HV charger tied to a face.

### 10.12 Repair

- **Parent:** DOCK. Repo mode: `docs/dittobot/MODES.md` Repair Mode and `docs/dittobot/specs/repair-mode.md`, **conceptual**, not a Phase 0 or Phase 1 requirement.
- **Hardware:** ordinary faces plus a diagnose / isolate / salvage / redock procedure. Not in-situ reprinting.
- **Power:** isolate electrically first. No cannibalizing a required load path.
- **Now vs gated:** gated / conceptual. Patterns can reuse Phase 1 undock order; the mode itself is later.
- **Failure modes:** removing a node that was carrying shear; remaining lattice drops below a safe reserve (the reserve number is not locked); treating the Mars-sim recovery as hardware evidence (the repo already forbids that).

### 10.13 Safe-stop / fall

- **Parent:** FLIGHT + SHELL. Draft-level; the pieces exist as interlocks, not as a fall-arrest system.
- **Hardware:** 35 N interrupt, thermal governor (41 °C / 36 °C), coil-fire interlock, default-off HV KILL, isolation monitor, proposed thrust cut on the 35 N interrupt (§8.8). A parachute or equivalent is a flagged low-altitude gap, not a solution.
- **Power:** a cut should dump thrust enable and leave the shell locked, not release every pin at once (a sudden full undock in mid-air is its own failure).
- **Now vs gated:** **bench interlocks are realistic now as firmware / fixture work**. A worn fall-arrest or low-altitude abort is gated and incomplete.
- **Failure modes:** low-altitude hover below any chute minimum; a “safe stop” that releases the shell; a kill path that is not default-off; skills overriding the interrupt (forbidden).

### 10.14 Other repo branches (brief)

These inherit the same face and the same honesty rule. All are paper or conceptual unless noted.

| Mode | Parent | Repo home | Now vs gated | Notes |
| :-- | :-- | :-- | :-- | :-- |
| Armored / protective shell | SHELL | `docs/MODES.md`, `docs/dittobot/specs/armored-shell.md` | Gated | Paper. Same structural-card gate as SHELL. Not a weapons mode. |
| Soft companion / clothing | SHELL (sparse, low force) | `docs/MODES.md`, `docs/dittobot/specs/soft-companion.md` | Gated | 35 N interrupt and soft skin mandatory. Intimate / adult listings in `COMPANION_TOOL_MODES.md` are out of scope. |
| Vehicle / rideable | SHELL + optional FLIGHT or a wheeled face | `docs/MODES.md`, `docs/dittobot/specs/vehicle-rideable.md` | Gated | Additive specialized faces, paper. |
| Habitat / shelter | SHELL | `docs/MODES.md`, `docs/dittobot/specs/habitat-shelter.md` | Gated, later | Sealing, coatings, pressure variants are conceptual. |
| Beacon | DOCK (mesh / converge) | `docs/dittobot/MODES.md`, `docs/dittobot/specs/beacon-mode.md` | Gated, conceptual | Carrier TBD (RF / acoustic / IR). Not a fielded SAR system. Soft-dock 2.5 mm is not a beacon range. |
| Split-merge | DOCK | `docs/dittobot/specs/split-merge.md`, Phase 4 | Phase 4 paper | Subgroups re-form meshes and power domains. Routing TBD. |
| Inward compaction / transport brick | DOCK | `docs/POST_2040_OUTLOOK.md` | Phase 4 / outlook | Do not mix with Marble. |
| Power share (lattice) | DOCK | `docs/dittobot/specs/power-sharing.md`, `PHASES.md` | Topology **TBD** | Required for any multi-tap suit, still undesigned. |

Tool, medical, agricultural, construction, and entertainment faces in `docs/dittobot/COMPANION_TOOL_MODES.md` are specialty payloads on the same dock. They are paper, they do not change Phase 0 locks, and they are not specified further here.

### 10.15 Realistic-now vs phase-gated

“Realistic now” means: can be attempted on the locked Phase 0 face, a bench fixture, and firmware interlocks, **without** a worn HV pack, a body-scale load path, or a new collapse architecture. Even these are **unmeasured** until a first coupon and a filled card exist.

| Mode | Realistic now? | Gate |
| :-- | :-- | :-- |
| Docking / assembly (single face coupon) | **Yes, as the current Phase 0 job** — protocol locked, article not yet measured | Phase 0 tests 1–7; ten-contact insertion / retention still UNVERIFIED |
| Tree / dock-stand (one or two bench docks) | **Yes, as a test-rig fixture** | Phase 0–1 paper stand; not a product |
| Charge / rest (bench, 12 V / 1.25 A, legal cell path) | **Yes, as fixture work** | Phase 0–1; HV-pack charging later |
| Tethered demo (isolated command, dummy or sub-scale load) | **Yes, as a bench / Phase 1–2 demo**, once written down | Not a flight claim |
| Safe-stop (firmware interlocks on the bench) | **Partial:** 35 N, thermal, coil-fire, default-off paths can be exercised on a fixture | Worn abort / fall-arrest is gated and incomplete |
| Banana form (one- or two-module cluster) | **Only as a form-factor reading of DOCK** | Still paper; no repo part |
| Flight / hover (free, human) | No | Phase 4+ / placeholder 5; 0–3 are sub-scale or tethered only |
| Glide (person-carrying) | No | Useful surface Phase 4+; 200 cells / 0.125 m² is not a wing |
| Shell / exoskeleton (body-scale) | No | Structural cards; vest cluster Phase 3; assist Phase 4+ |
| Buff / strength assist | No | Same as SHELL; current coils are not assist motors |
| Kung-fu / actuation burst as an “instant” act | No | Coupon pulse is Phase 0; a many-joint burst fights one-coil-at-a-time; not a strike |
| Marble / pocket | No | Face is rigid; Marble is Phase 1 scheduled / TBD after Phase 0 lands |
| Repair, Beacon, split-merge, habitat, vehicle, armored shell, soft clothing | No | Conceptual or later-phase paper |

---

## Document index used

- [`README.md`](../../../README.md)
- [`docs/LOCKS.md`](../../LOCKS.md)
- [`docs/DESIGN.md`](../../DESIGN.md)
- [`docs/PAPER_STATUS.md`](../../PAPER_STATUS.md)
- [`docs/PHASE0.md`](../../PHASE0.md)
- [`docs/PHASE1.md`](../../PHASE1.md)
- [`docs/dittobot/PHASES.md`](../PHASES.md)
- [`docs/dittobot/POWER_ARCHITECTURE.md`](../POWER_ARCHITECTURE.md)
- [`docs/dittobot/specs/README.md`](README.md)
- [`docs/dittobot/specs/flight-suit.md`](flight-suit.md)
- [`docs/dittobot/specs/exoskeleton.md`](exoskeleton.md)
- [`docs/MODES.md`](../../MODES.md)
- [`docs/EXTREME_ENVIRONMENTS.md`](../../EXTREME_ENVIRONMENTS.md)
- [`docs/POST_2040_OUTLOOK.md`](../../POST_2040_OUTLOOK.md)
- [`docs/HARDWARE_MAPPING.md`](../../HARDWARE_MAPPING.md)
- [`docs/BOARD_REVISION_SPEC.md`](../../BOARD_REVISION_SPEC.md)
- [`docs/BENCH_TARGET_SPEC.md`](../../BENCH_TARGET_SPEC.md)
- [`docs/dittobot_power_addendum_v3.txt`](../../dittobot_power_addendum_v3.txt)
- [`docs/dittobot/BILL_OF_MATERIALS.md`](../BILL_OF_MATERIALS.md)
- [`docs/dittobot/TEST_RIG.md`](../TEST_RIG.md)
- [`docs/FIRST_ARTICLE.md`](../../FIRST_ARTICLE.md)
- [`docs/STATUS.md`](../../STATUS.md)
- [`docs/MEASUREMENT_CARD.md`](../../MEASUREMENT_CARD.md) (referenced; fill with measured data)
- [`firmware/pulse_driver.cpp`](../../../firmware/pulse_driver.cpp) (pin names and governor behavior, as cited in docs)

Paper until measured. Credit follows data.
