/* ov020 is the Quiz UI/graphics overlay: tilemap-fill loops, OBJ/BG setup via NitroSDK, a small camera
 * state struct, and a script-step dispatcher. The clean-C yield here is the call-wrapper + simple-loop
 * + predicate subset.
 *
 * Entries above are SKETCH.
 */
#ifndef OV020_CORE_H
#define OV020_CORE_H

/* --- work-buffer getters (all take NO args; return a VRAM/work-buffer base;
 *     df0c/e1cc return int, df40/e200 return void*) ----------------------- */
extern void *func_0208df40(void);
extern void *G2S_GetBG0ScrPtr(void);
extern int   G2_GetBG1CharPtr(void);
extern int   G2_GetBG1ScrPtr(void);

/* --- tile/buffer fill sinks --------------------------------------------- */
extern void MIi_CpuClear16(int val, void *dest, unsigned int size);  /* DMA-ish fill */
extern void Fill32(int v, void *dst, int size);

/* --- dominant data bases ------------------------------------------------ */
/* The quiz state, gOv020_Allocator to 021adfc8, belongs to
 * Ov020_ReadQuizText.c, which holds every function that uses it. */
extern char gOv020_BgFiles[];   /* file-path / archive handle table     */

/* --- shared NitroSDK / engine sinks (already named in the tree) ---------
 *   func_02006bf0(arc, mode, 0) -> handle     open archive file
 *   func_02006e00(handle)                      free/close a handle
 *   func_0201d428(&bgcfg) / func_0201e564(&bgcfg)   read / commit BG config
 *   func_020060f4(&x, &y)                      read the touch/cursor point
 *   NNS_G2dGetCellDataByIdx(set, kind) -> spr            acquire an OBJ display item
 *   Ov020_AddCellSprites(a1, a2, spr, *pair, z0, z1)   OBJ position dispatch
 */

/* Shapes that yield clean C here:
 *  - single fill-call wrapper:   021aafcc (MIi_CpuClear16), 021ab338 (Fill32)
 *  - single-call fixed-iter loop: 021aad2c (3x), 021aaf8c (18x), 021ab2e8 (4x)
 *      [held loop-invariant consts land in callee-saved regs — matches]
 *  - point-in-rect predicate:    021aa6cc  (func_020060f4 + && chain)
 *  - scratch-buffer path open:   021aa5ec  (stack buf + func_02006bf0)
 */

/* - BG-CONFIG BUILDER family (4): 021aaa9c (seed), 021aab10, 021aab98,
 *    021aa908. Open archive entry via func_02006bf0(*(ade88+off),4,0); fill a
 *    0x28-byte stack BgCfg via func_0201d428(&cfg); set f14 (u16 priority/
 *    mosaic nibble), f18 (int char-base, & ~0x1c000 | base), optional fc/f10;
 *    commit func_0201e564(&cfg); free func_02006e00(h). LEVER: the field STORE
 *    ORDER must match the orig (`f0` before the 2nd `f14` write) — a plain
 *    statement reorder flipped 93%->100%. cfg escapes (& passed to d47c) so
 *    mwcc re-reads f14 between the two writes (no volatile needed). aab10/aab98
 *    select the archive offset by a 2-call if/else (branch-tail duplication).
 *  - 021aa59c: path/lang-byte builder; the 3-bit region selector at
 *    data_02104e6c+4 MUST be a real bitfield (`unsigned r:3`) to get orig's
 *    lsl#29;lsr#29 (a plain `& 7` folds to `and #7`; gotcha 25).
 *  - 021ab6b8: 2-call layout-metrics accessor (per-row params at
 *    adec4/adec8[a0], stride 0x10; 5th arg on the stack).
 * =======================================================================
 */

#endif /* OV020_CORE_H */
