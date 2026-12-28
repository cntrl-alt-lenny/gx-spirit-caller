#include "game/display_tables.h"

/* gTextNibblePixels — 16-entry nibble-spread lookup table (32 bytes).
 *
 * Split from the original 96-byte opaque blob (cm-data-020b4680-carve):
 * both consumers (Text_BlitOwnGlyph, Text_BlitOwnOutline) mask their index to
 * `& 0xf` before an `lsl #1` u16-stride load -- a hardware-enforced
 * [0,15] bound, not an inference -- so only the first 32 bytes are ever
 * reachable. table[n] spreads the 4 bits of n into 4 nibble lanes
 * (e.g. table[5] = table[0b0101] = 0x1010, table[11] = table[0b1011] =
 * 0x1101). The next 64 bytes are split between the 12 halfwords of
 * data_020b46a0 and the 40 bytes of data_020b46b8.
 */

const unsigned short gTextNibblePixels[16] = {
    0x0000, 0x1000, 0x0100, 0x1100, 0x0010, 0x1010, 0x0110, 0x1110,
    0x0001, 0x1001, 0x0101, 0x1101, 0x0011, 0x1011, 0x0111, 0x1111,
};
