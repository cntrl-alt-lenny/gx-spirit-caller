/* SOC_U32to4U8: store a 32-bit word big-endian into a byte buffer.
 *   dst[0] = (u8)(v >> 24);
 *   dst[1] = (u8)(v >> 16);
 *   dst[2] = (u8)(v >> 8);
 *   dst[3] = (u8) v;
 */

#include "../game/gs_sockets.h"

void SOC_U32to4U8(unsigned int v, unsigned char *dst) {
    dst[0] = (unsigned char)(v >> 24);
    dst[1] = (unsigned char)(v >> 16);
    dst[2] = (unsigned char)(v >> 8);
    dst[3] = (unsigned char)v;
}
