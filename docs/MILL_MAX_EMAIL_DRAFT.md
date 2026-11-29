# Mill-Max spring confirmation email draft

**Status:** DRAFT — not sent. This file is a draft only. Nobody has contacted Mill-Max, and this draft must not be sent by anyone other than Craig.

**Author:** Craig Ralls  
**Date:** 2026-11-28

**Recipient:** Mill-Max technical sales  
**Address:** [PLACEHOLDER — no contact details recorded here]

**Subject:** Confirmation requested: spring #72 mid-stroke force (35 gf vs 45 gf) and 0914-body availability

---

Hello,

I am writing to confirm a few published values before we select a spring-loaded pin for a low-volume design. We have not placed an order and have not selected a part number.

1. **Mid-stroke force of spring #72.**  
   The 2021 Discrete Spring-Loaded Contacts catalog (`023M-028M`, [PDF](https://www.mill-max.com/sites/default/files/external/catalog/2021-02/023M-028M.pdf)) lists spring #72 at **35 gf** mid-stroke (15 gf initial; 0.7 mm mid-stroke / 1.4 mm max stroke).  
   The low-force spring announcement ([Introducing low-force spring options for high-reliability spring-loaded interconnects](https://www.mill-max.com/products/new/introducing-low-force-spring-options-for-high-reliability-spring-loaded-interconnects)) quotes #72 at **45 gf** on the 0933 / 0992 bodies (described there as a 25% reduction versus the standard spring).  
   Could you confirm in writing the mid-stroke force of spring #72, and whether that figure depends on the body it is fitted to?

2. **Availability on the 0914 body.**  
   Our current comparable part is `0914-X-15-20-77-14-11-0` (spring #77). For this design the power-pin plunger diameter is **1.0 mm**. Is spring #72, or any spring in the **30–40 gf** mid-stroke range, available on the 0914 body? If not, what is the closest body that can take #72 (or another 30–40 gf spring) with a plunger at or near 1.0 mm?

3. **Continuous current rating at that spring.**  
   The 2021 catalog lists **2 A continuous** / 3 A peak for the 0914 family. What is the continuous current rating of a 0914 (or of the closest recommended body) when fitted with #72 or the 30–40 gf spring you would recommend?

4. **Lead time and minimum order quantity** for that configuration, if you can share them.

For context only: the face bus this pin would serve is backed by a 2 A polyfuse as a slow backup (polyfuse part number still TBD). We understand Mill-Max does not manufacture polyfuses; no action is requested on the fuse.

Thank you,  
Craig Ralls

---

## Notes for Craig

These notes are not part of the email. They record a quick check on the phrase "850-series spring" from your message. Nothing below was sent.

- A search of this repo (2026-11-28) finds no "850-series spring", no `0850` / `#850` / "850 series" pin, and no Mill-Max part whose spring code is 850. The lower-force path already recorded in `BENCH_TARGET_SPEC` and the BOM is spring **#72**, with the published example `0906-1-15-20-72-14-11-0` (not a selected PN). This draft therefore asks about **#72**.

- Mill-Max spring identifiers in official numbering are **two-digit spring codes** in the part number (the announcement FAQ states that the 10th and 11th digits identify the spring; e.g. `…-72-…` or `…-77-…`). There is no verified spring numbered 850.

- Mill-Max **does** have an **0850** through-hole power spring-pin *body* series. Official pages curl 200 on 2026-11-28: the series page ([0850](https://www.mill-max.com/products/discrete-spring-loaded-pins/through-hole-mount-spring-loaded-pin/0850)) and an example part [`0850-0-15-20-83-14-11-0`](https://www.mill-max.com/products/discrete-spring-loaded-pins/through-hole-mount-spring-loaded-pin/0850/0850-0-15-20-83-14-11-0). That example uses spring **#83**, not a spring named 850. The series-page filter also lists spring **#63** ("Low Force") and **#83** ("High Force"); a mid-stroke force for #63 on the 0850 body was not verified from the page text alone. The 2021 catalog (`023M-028M`) shows 0850 among the 08xx power pins, with catalog spring tables for that family listing **#82 / #83** (not a 30–40 gf spring). The 0850 plunger in that catalog is **1.27 mm** diameter with a **2.29 mm** minimum mounting hole — not the Rev C 1.0 mm comparable — so it is not treated as a substitute in the draft. Mill-Max should still be the one to name the closest 0914 alternative.

- A separate, older Mill-Max interconnect family is also labelled **Series 850 / 851 / 852 / 853** (0.050" grid headers and sockets). That is not a spring-loaded pin and is not a spring number.

- Nothing verified matches an "850-series spring" in the 30–40 gf band this draft is asking about. If you meant the **0850 body**, say so before sending; the questions below would need to be rewritten, because 0850 is a different body and the catalog springs on it are not #72.

- The working product page for the comparable 0914 part (curl 200 on 2026-11-28) is [0914-0-15-20-77-14-11-0](https://www.mill-max.com/products/discrete-spring-loaded-pins/spring-loaded-pin-with-standard-tail/0914/0914-0-15-20-77-14-11-0). A through-hole-mount URL path for the same family 404'd; the draft cites the catalog part and does not depend on that broken path.

- Do not invent a polyfuse PN in any reply or follow-up. Mill-Max is not being asked for a fuse recommendation.
