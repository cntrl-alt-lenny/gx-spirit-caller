/* Picked over ov019 / ov003 for the richest CLONE FAMILIES — the cell-config draw, the bind-base OAM-
 * flag op, and the BG-config builder each recur, and the ov017/ov020 recipes transfer wholesale.
 *
 * This header is a knowledge sketch, NOT a compiled dependency — the matched .c files keep their own
 * inline externs (same convention as ov017_core.h).
 */
#ifndef OV018_CORE_H
#define OV018_CORE_H

/* Shared OAM control half-word at oam+0x9b4. bit0 is the per-row ready /
 * highlight latch read across the tick + input + dispatch handlers; the orig
 * extracts it with lsl#31;lsr#31, so a real 1-bit u16 bitfield (NOT `& 1`,
 * which folds to `and`) is required to reproduce the shift. bit1 / bit2 are
 * set with a plain `*(u16*)(oam+0x9b4) |= n`. */
typedef struct {
    unsigned short b0 : 1;
} OamCtl;

/* --- dominant data bases ------------------------------------------------ */
extern char data_ov018_021ad7c8[]; /* menu/OAM state block (see field map)   */
extern char data_ov018_021ad780[]; /* sound/scroll register block            */
extern char data_02103fcc[];       /* global arm9 main state                 */
extern char data_02104acc[];       /* input block: +0x54/+0x56 key words     */
extern char data_ov018_021ad658[]; /* cell-archive id table [mode<<5 + n*4]  */

/* data_ov018_021ad7c8 (the menu/OAM state block) field map:
 *   +0x000 (int) kind/script id (switch discriminant: 0xc/0xe/0xf)
 *   +0x004 (int) count field (D-pad up/down target, floor 0)
 *   +0x008 (int) fade step    +0x00c (int) fade level
 *   +0x8e0 [idx<<2] glyph-handle table (idx = mode 0/1)
 *   +0x964 OAM cell region (built as +0x164 then +0x800; func_020943b0 dst)
 *   +0x966 cell-attr slot (forwarder target, ad8a8+0x66+0x900)
 *   +0x984 (int) repeat/redraw latch (zeroed on every input edge)
 *   +0x9b4 (u16) OamCtl word (bit0 ready, bit1, bit2 redraw)
 * data_ov018_021ad780: +0x50/+0x54 scroll/fade-timer, +0x8f8 attr word,
 *   +0x9cc packed fixed-point field (>>12 for the angle math).
 * data_02103fcc: +0x34 mode, +0x3c confirm-state, +0xb6c step counter. */


#endif /* OV018_CORE_H */
