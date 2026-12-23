/* Despite an early "low-yield" flag, the open/teardown/init call-wrapper subset matched cleanly. */
#ifndef OV007_CORE_H
#define OV007_CORE_H

/* --- dominant data bases ------------------------------------------------ */
extern char data_ov007_021b2fb8[];  /* slot-descriptor table (row 0x20, col 4) */
extern char data_ov007_0223342c[];  /* work block A controller                 */
extern char data_ov007_022333d0[];  /* work block B controller                 */
extern char data_ov007_021b3380[];  /* script step-handler fn-ptr table        */
extern char data_ov007_021b2ea0[];  /* script step state [+0]=idx [+4]=timer   */

/* §DEFERRED — recurring Mac-lane shapes (MAC-PHASE DEDUP WORKLIST — same wall,
 *  many overlays; one Mac fix clears all sites):
 *   021b2180  script-step dispatcher post-blx increment rotation — = ov017
 *             021b2b8c / ov019 021b25d0 / ov014 021b25ec. **4th overlay.**
 *   021b24a0  switch-discriminant r0/r1 (3-state machine) — = ov017 021b32dc /
 *             ov014 021b2dec. **3rd overlay.**
 *   021b27c4  BGCNT bit-manip caller-saved field-reg dance — = ov014 021b4710 /
 *             021b40b8 (here the if/else doubles it; field in r3 vs reused read).
 *   021b2d84 (83%) value-list search: caller-saved address-computation reg swap
 *             (data-ptr r1 vs r2); reorder made it worse.
 *   021b2530  init with smulbb (constant-0 short index — mwcc folds my const, so
 *             no smulbb); 021b2df0 sibling search loop.
 *   021b21d8/2694/2fb8/3c20 big builders.
 * =======================================================================
 */

#endif /* OV007_CORE_H */
