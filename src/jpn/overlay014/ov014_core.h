/* THIN for clean C: no clone families (the lone 0x7c size-pair is coincidental), and the residue is
 * dominated by the SAME Mac-lane shapes already catalogued in ov017/ov019 — see §DEFERRED.
 */
#ifndef OV014_CORE_H
#define OV014_CORE_H

/* Touch hit-test rect (021b33f0 / 021b3340): x/y u16, w/h u8 (+ attr u16 at
 * +0xa for the 021b3340 payload variant). */
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned char w;
    unsigned char h;
} Rect;

/* --- dominant data bases ------------------------------------------------ */
extern char data_ov014_021b4f40[];  /* scene lock/state: +0x44 transition lock */
extern char data_ov014_02234f94[];  /* pane-A controller struct                */
extern char data_ov014_02234ff4[];  /* pane-B controller struct                */
extern char data_ov014_02234fe0[];  /* render-task handle pair                 */

/* §DEFERRED — ov014's gap is mostly the SAME Mac-lane shapes as ov017/ov019:
 *   021b2dec  3-state slide anim: switch-discriminant r0/r1 (= ov017 021b32dc).
 *   021b25ec  script-step dispatcher: post-blx increment rotation (= ov017
 *             021b2b8c / ov019 021b25d0) — the THIRD overlay with this exact wall.
 *   021b3a9c  held-const teardown loop: LICM base/const numbering (= ov017
 *             021b6674).
 *   021b4710 (60%) / 021b40b8: BGCNT bit-manip — the field intermediate lands in
 *             a different caller-saved reg (orig r12/ip vs mine reuses a read
 *             reg); MMIO read-twice is fine, the register dance is Mac-only.
 *   021b3ec4 (26%) loop teardown: strength-reduction differs (orig 3 pointer IVs;
 *             explicit-IV reshape only reached 26%). SR-class, Mac.
 *   021b2544 (80%) / 021b264c (95.8%): clean bodies (direct-MMIO + nested ifs /
 *             3-bit bitfield compare) but a gotcha-20 BLOCK-LAYOUT placement
 *             diff in the nested-if exit; nested vs guard forms both tried.
 *   021b4148 RGB555 bit-pack (frameless), caller-saved like ov019 021b27dc.
 *   021b2180/2fb8/3568/3938/4040/3c20… big render/init builders.
 * =======================================================================
 */

#endif /* OV014_CORE_H */
