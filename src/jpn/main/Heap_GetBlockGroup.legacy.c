/* The two casts preserve the byte mask followed by a halfword conversion. */

#include "../game/heap_ops.h"

unsigned int Heap_GetBlockGroup(unsigned short *p) {
    /* p is offset such that p[-7] reads the u16 at byte offset -14 */
    unsigned int v = (unsigned char)*(p - 7);
    return (unsigned short)v;
}
