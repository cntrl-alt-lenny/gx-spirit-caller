/* ov009_core.h — shared notes for the overlay-009 clean-C co-drain.
 *
 * ov009 is a scene/transition controller overlay (it sits in the overlay-0/2 swap base range
 * 0x021aa…0x021ad).
 *
 * Two sub-objects drive most of it:
 *   data_ov009_021adb74 — the scene/board controller (021ab768 builds it,
 *                         021ab830 steps it, 021ad65c tears it down).
 *   data_ov009_021adb20 — the input/panel object (021ab6d4 enables it,
 *                         021ab24c polls it, 021ab294/021ad65c drive it).
 * Both are passed by pointer; methods index int fields (o[0x8] surface,
 * o[0xc] frame, o[0x10] live flag, o[0x18] selection, o[0x24] state,
 * o[0x2c] handle, o[0x30] frame-counter).
 *
 * NOTE: ov009 has NO clone families — the size-histogram pairs (0x44/0x80/0xe8) are coincidental, all
 * distinct logic.
 */
#ifndef OV009_CORE_H
#define OV009_CORE_H

extern char data_ov009_021adb74[];
extern char data_ov009_021adb20[];

/* Reshape levers re-proven / refined this wave:
 *  (1) BRANCH-TO-SHARED-RETURN (021ab66c, re-proven from ov003 021ccd1c): a guard
 *      `if (cond) return K; <work>; return K;` (same K both sides) emits an INLINE
 *      conditional return (moveq/ldmeqia); rewrite as `if (!cond) { <work> } return
 *      K;` (guard skips the work, single trailing return) to get the orig's branch.
 *  (2) `&` OPERAND ORDER picks the tst register (021ad0dc): `mask & (1<<s)` put the
 *      mask in the wrong reg; `(1<<s) & mask` flipped it to 100%.
 *  (3) SHIFTED-OPERAND-FIRST for an `orr` dest reuse (021ad5dc, NEW): `A | (B<<k)`
 *      made mwcc reuse B's reg as the destination; writing `(B<<k) | A` makes it
 *      reuse A's reg (matching the orig `orr Rd, RA, RB lsl#k` with Rd==RA).
 */

#endif /* OV009_CORE_H */
