/* Entries ABOVE it are SKETCH — inferred from the gap disassembly, not yet byte-verified field-by-
 * field. Promote sketch entries into VERIFIED as waves prove them, exactly like ov006_core.h.
 *
 * STYLE: like ov006, the reachable cohort mostly calls ALREADY-MATCHED sinks (handle/actor accessors)
 * + reads/writes fields of the dominant state struct.
 */
#ifndef OV011_CORE_H
#define OV011_CORE_H

/* --- dominant data bases (declare `extern char foo[]`; gotcha 2: char[] so
 *     `base + off` is the address, no extra deref) ----------------------- */
extern char data_ov011_021d3f20[];   /* primary camera/view state struct    */
extern char data_ov011_021d3f5c[];   /* secondary view state (parallel)     */
extern char data_ov011_021d4030[];   /* handle table, indexed [idx << 2]    */
extern char data_ov011_021d40c0[];   /* actor table, stride 0x14            */
extern char data_ov011_021d4580[];   /* parallel coord array X, stride 0x28  */
extern char data_ov011_021d4584[];   /* parallel coord array Y, stride 0x28  */
extern char data_ov011_021d4590[];   /* parallel coord array X', stride 0x28 */
extern char data_ov011_021d4594[];   /* parallel coord array Y', stride 0x28 */

/* --- data_ov011_021d3f20 field map (byte offsets; § = byte-verified) ----
 *   +0x114 / +0x118  handle ptrs, freed via NNS_G2dTickCellAnimation(h, 0x1000)   §
 *   +0x174           handle ptr, guarded-freed                         §
 *   +0x238 / +0x23c  view origin x / y (fixed-point .12)
 *   +0x258..+0x270   prev / limit coords
 *   +0x2a0           mode word (0 / 1 switch discriminant)             §
 *   +0x2a4           packed: 4-bit field at bits 16:13                 §
 *   +0x2a8           blend field (low 16 bits cleared by 021ca520)
 *   +0x2ac           2-bit field at bits 19:18 (021cefe0 reads it)     §
 *   +0x2b0           blend bitfield: bits 12:9 nibble, & 0xffe01fff     §
 *   +0x2bc           bit26 / bits 21:18 config field                   §
 * (data_ov011_021d3f5c mirrors many of these for the second view.)        */

/* --- shared sinks (already in the tree; `extern` from existing decls) ----
 *   NNS_G2dTickCellAnimation(handle, flags)        free/release a handle (flags 0x1000)
 *   func_0201e790/7ec/7f4/800/80c(h)    handle/cell-engine accessors
 *   func_0201e910 / func_0201ea4c(...)  cell-config sinks (stack-arg heavy)
 *   func_02018b8c(id)  -> actor*        resolve an actor record by id
 *   func_ov000_021ac458/560/72c/770/   actor-table element ops (stride 0x14)
 *            7a8/750/760/7c4(entry,...)
 *   GetSystemWork() -> u32*             NitroSDK system work area
 */

/* WALL (do NOT grind): multi-field RMW *leaves* on data_ov011_021d3f20 that
 * hold a mask constant or a second base across >=2 field RMWs. mwcc pools the
 * field ADDRESS into a register (instead of `[base, #off]`), shifting reg
 * allocation; no source phrasing recovers it (3 forms tried). Reverted
 * 021ca520 / 021ca550 / 021cce78. SINGLE-field RMW is fine.
 * =======================================================================
 */


/* CELL-CONFIG SINK FAMILIES cracked (the headline lever — these sinks are
 * stack-arg-heavy with NO prior C convention; reconstruct from the frame:
 * r0-r3 = args 1-4, sp[0],sp[4],… = args 5+, locals sit ABOVE the outgoing-arg
 * area; mwcc emits `stmib` for the consecutive arg stores):
 *  - func_0201e910(mode, h->unk2C, &cfg, 0, …8 stack ints): 021cc7f8, 021cc360,
 *    021cc500  [arg2 is h->unk2C; cfg = 2-int local OR an incoming pointer]
 *  - func_0201ea4c(mode, h, p5, sub, …): 021cbaa0  [arg2 is h itself]
 *  - func_0201ef3c(&f0, &f1, &f2, 0x6800, …, &data_3138[(arg0-1)*16], …):
 *    021ccf84  [address-of-field args: `s + 0xBC` -> `add r0,r4,#188`]
 * Handle tables: 021d4030/4120/4140/4154/4174 and ov000 021c74ec, indexed
 * [idx<<2]; h->unk2C at +0x2C; release via NNS_G2dTickCellAnimation(h, 0x1000).
 */

/* `(x + ((x>>11)>>>20)) >> 12`) — write the plain `expr / 4096` (021cc750, which 1-reg-walled on an
 * unrelated load-dest).
 */

#endif /* OV011_CORE_H */
