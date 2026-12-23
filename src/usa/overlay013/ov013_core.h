/* ov013_core.h — shared notes for the overlay-013 clean-C co-drain.
 *
 * ov013 is a small paged-menu overlay (tab/page slides, a BLDALPHA fader, a slot→cell map). Partially
 * pre-existing (data_ov013_*, one .s func, ov013_021c9f18).
 *
 * Key globals:
 *   data_ov013_021cbb20 — display/config block ([0x178]/[0x17c] the two .12
 *     fade levels for BLDALPHA, [0x1a4] packs the current page in bits [20:18]).
 *   data_ov013_021cbb5c — page state ([0x168] also carries the page nibble in
 *     bits [20:18]). Hoist it to a callee-saved reg when used after calls.
 *   data_02103fcc — shared global ([0xb6c] step cursor, [0x3c]/[0x40] pending).
 *
 * NOTE: the one size-histogram pair (0x138: 021c9f44 / 021ca07c) is coincidental
 * AGAIN — both use the func_0201d428 struct-config helper but have different
 * prologues and bodies. ov009 / ov012 / ov013 all had zero real clone families;
 * read the seeds. Sizes from symbols.txt, not disasm line-count.
 */
#ifndef OV013_CORE_H
#define OV013_CORE_H

extern char data_ov013_021cbb20[];
extern char data_ov013_021cbb5c[];


#endif /* OV013_CORE_H */
