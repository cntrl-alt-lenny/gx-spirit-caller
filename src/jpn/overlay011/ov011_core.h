/* Field offsets marked with § have been checked against the original instructions. */
#ifndef OV011_CORE_H
#define OV011_CORE_H

/* --- dominant data bases (declare `extern char foo[]`; gotcha 2: char[] so
 *     `base + off` is the address, no extra deref) ----------------------- */
extern char data_ov011_021d3f20[];   /* primary camera/view state struct    */
extern char gOv011_Map[];   /* secondary view state (parallel)     */
extern char gOv011_PersonSprites[];   /* handle table, indexed [idx << 2]    */
extern char gOv011_Buttons[];   /* actor table, stride 0x14            */
extern char gOv011_People[];   /* parallel coord array X, stride 0x28  */
extern char gOv011_PeopleY[];   /* parallel coord array Y, stride 0x28  */
extern char gOv011_PeopleIconTiles[];   /* parallel coord array X', stride 0x28 */
extern char gOv011_PeopleIconPalettes[];   /* parallel coord array Y', stride 0x28 */

/* --- data_ov011_021d3f20 field map (byte offsets; § = byte-verified) ----
 *   +0x114 / +0x118  handle ptrs, freed via NNS_G2dTickCellAnimation(h, 0x1000)   §
 *   +0x174           handle ptr, guarded-freed                         §
 *   +0x238 / +0x23c  view origin x / y (fixed-point .12)
 *   +0x258..+0x270   prev / limit coords
 *   +0x2a0           mode word (0 / 1 switch discriminant)             §
 *   +0x2a4           packed: 4-bit field at bits 16:13                 §
 *   +0x2a8           blend field (low 16 bits cleared by Ov011_StartHighlight)
 *   +0x2ac           2-bit field at bits 19:18 (Ov011_IsNotWalking reads it)     §
 *   +0x2b0           blend bitfield: bits 12:9 nibble, & 0xffe01fff     §
 *   +0x2bc           bit26 / bits 21:18 config field                   §
 * (gOv011_Map mirrors many of these for the second view.)        */

/* --- shared sinks (already in the tree; `extern` from existing decls) ----
 *   NNS_G2dTickCellAnimation(handle, flags)        free/release a handle (flags 0x1000)
 *   CellAnimation_*(h), e.g. CellAnimation_IsPlaying   handle/cell-engine accessors
 *   SpriteList_AddCell / SpriteList_AddAnimation(...)  cell-config sinks (stack-arg heavy)
 *   Duelist_GetState(id)  -> actor*        resolve an actor record by id
 *   Ov000_*Button*(entry,...), e.g. Ov000_SetButtonActive   actor-table element ops (stride 0x14)
 *   GetSystemWork() -> u32*             NitroSDK system work area
 */

/* WALL (do NOT grind): multi-field RMW *leaves* on data_ov011_021d3f20 that
 * hold a mask constant or a second base across >=2 field RMWs. mwcc pools the
 * field ADDRESS into a register (instead of `[base, #off]`), shifting reg
 * allocation; no source phrasing recovers it (3 forms tried). Reverted
 * Ov011_StartHighlight / Ov011_EndHighlight / Ov011_ScrollToTarget. SINGLE-field RMW is fine.
 * =======================================================================
 */


/* CELL-CONFIG SINK FAMILIES cracked (the headline lever — these sinks are
 * stack-arg-heavy with NO prior C convention; reconstruct from the frame:
 * r0-r3 = args 1-4, sp[0],sp[4],… = args 5+, locals sit ABOVE the outgoing-arg
 * area; mwcc emits `stmib` for the consecutive arg stores):
 *  - SpriteList_AddCell(mode, h->unk2C, &cfg, 0, …8 stack ints): Ov011_DrawWeekday,
 *  Ov011_AddButtonSprites,
 *    Ov011_AddBarSprites  [arg2 is h->unk2C; cfg = 2-int local OR an incoming pointer]
 *  - SpriteList_AddAnimation(mode, h, p5, sub, …): Ov011_AddRadarSprites  [arg2 is h itself]
 *  - SpriteSet_Load(&f0, &f1, &f2, 0x6800, …, &gOv011_PlaceFiles[arg0 - 1], …):
 *    Ov011_LoadPlaceSprites  [address-of-field args: `s + 0xBC` -> `add r0,r4,#188`]
 * Handle tables: gOv011_PersonSprites, gOv011_ButtonSprites, gOv011_RadarSprites,
 * gOv011_PlaceSprites, gOv011_EventSprites and ov000 021c74ec, indexed
 * [idx<<2]; h->unk2C at +0x2C; release via NNS_G2dTickCellAnimation(h, 0x1000).
 */

/* `(x + ((x>>11)>>>20)) >> 12`) — write the plain `expr / 4096` (Ov011_UpdateTimeBar, which
 * 1-reg-walled on an
 * unrelated load-dest).
 */

#endif /* OV011_CORE_H */
