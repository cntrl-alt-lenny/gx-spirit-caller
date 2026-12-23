/* The §VERIFIED block at the bottom is byte-proven; entries above are SKETCH. STYLE like ov011: most
 * files just `extern` the sink + data base locally and write the body; this header documents the
 * shared bases so the wave doesn't re-derive offsets.
 */
#ifndef OV004_CORE_H
#define OV004_CORE_H

/* --- dominant data bases (extern char foo[]; base+off is the address) ----- */
extern char data_ov004_0220b2a0[];   /* primary BSS state struct             */
extern char data_ov004_02291388[];   /* global lock flag (timer gate)         */

/* --- data_ov004_0220b2a0 field map (byte offsets; § = byte-verified) ------
 *   The agreed layout is Ov004Scene in include/game/ov004_core.h. Files that
 *   include this header still use byte offsets into the same object.
 *   +0x84    current-id latch (set-if-changed, then func_021c9e10(id+219))  §
 *   +0x228   active flag (!=0 gate)                                          §
 *   +0x230   mode word (== 3 check)                                         §
 *   +0x68    per-index signed field at [base + idx*4 + 0x68]                §
 */

/* --- shared sinks (extern from existing decls) ----------------------------
 *   func_0202c06c(id) -> int            sound/se trigger (also ov011)
 *   func_ov004_021c9e10(id)             id-change handler
 */

/* GOTCHAS (ov004-specific):
 *  - cached-base mandatory for global accessors (021c9c80, no global, matched raw).
 *  - guard-flip block layout: `if(active) return cmp; return 0;` (021d9734).
 *  - m2c_feed MISLABELS main-arm9 data syms with the ov004 prefix: a 0x0210xxxx
 *    sym shows as data_ov004_02104e6c but the real name is data_02104e6c (no
 *    prefix) -> else mwldarm Undefined. Use the bare data_0210xxxx name.
 *  - objdump offsets are DECIMAL (132=0x84, 136=0x88, 84=0x54).
 *  - THUMB cohort (021dbxxx generic utils) = Thumb-align wall -> .s escape, NOT
 *    clean-C. This header/track is the ARM cohort only.
 *
 * WALL: 021d8c30 (MMIO BLDCNT bitfield RMW — orig uses ip scratch for field>>8,
 * mwcc reuses r2; 1 reg off).
 * =======================================================================
 */

/* Families added:
 *  - id-latch sib 021da634; handle-free sib 021cfac0 (x3).
 *  - status-message: 021cea44, 021d95b4, 021d9564, 021ce904, 021d9510
 *    (buf = 2-u16 local {tag, b500.field}; 02034838(3,buf,4); then
 *     func_020371b8(ID, -1, 0, 1) -> mwcc emits `mov rX,#ID; sub rY,rX,#(ID+1)`,
 *     does NOT fold the -1. ids 66/58/56 confirmed.)
 *  - timer-setter 021d46dc/021d4878; struct-copy dispatch 021cc66c
 *    (Copy32(dst,src,n)/Fill32(val,dst,n) + guard-flip); state-machine 021d7b14;
 *    cell-config 021da684 (021c9fc4 6-arg).
 */

/* Recipes: tail-call (void fn, last stmt func_X(), no frame -> `bx ip`; dcheck
 * normalises bx<reg>); a `mov r0,#0` before a dispatch branch is the callee ARG
 * (021d1038(0)); `-N` literal quirk works for any sink (0208e20c(reg,28,-16) ->
 * mov;sub); re-read a field when orig reloads it (021ce968); cell-config base is
 * NOT cached when calls separate the accesses (021cbea4 vs 021da684 which is).
 *
 * NEW WALLS: loop strength-reduction (021d7768/021da908 — mwcc keeps a separate
 * i*N counter vs orig inline `add base,i,lsl#k`); fn-ptr-by-field reg (021d5a28);
 * magic-/1000 division (021d3d04); stack-heavy sinks (021c9fc4/cb698/cb488).
 *
 * Else clean-C ~6/wave, or pivot overlay. The 0x100-0x200 ov004 tier is untouched.
 * =======================================================================
 */






#endif /* OV004_CORE_H */
