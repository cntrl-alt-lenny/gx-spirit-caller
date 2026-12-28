#include "../game/card_tables.h"

/* gCardGenrePictureNumbers -- 34-entry short lookup table (68 bytes, 4-aligned).
 *
 * Sole consumer CardText_LoadEffectPicture: `ldrsh r2, [r2, r1]` with r1 = arg1<<1
 * (computed stride, signed halfword) -> OS_SPrintf(buf, fmt,
 * gCardGenrePictureNumbers[arg1]). arg1 is proven bounded to [0,33] two ways: the
 * outer loop bound (CardText_DrawData, `cmp r6,#0x22`) and the value fed
 * in, gCardGenreDisplayOrder[r6] -- an already-shipped, proven bijective
 * permutation of 0..33 (src/main/gCardGenreDisplayOrder.c). Content is itself a
 * clean bijection of 1..34, and a pre-existing independent dossier already
 * reconstructed the same `extern short gCardGenrePictureNumbers[]` typing.
 */

const short gCardGenrePictureNumbers[34] = {
    30, 29, 20, 33, 16, 21, 22, 23, 14, 15, 3, 2, 5, 4, 1, 19, 24, 27,
    28, 25, 26, 34, 13, 7, 8, 9, 6, 12, 10, 11, 31, 32, 17, 18,
};
