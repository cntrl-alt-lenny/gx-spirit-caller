#include "../game/network_text.h"

/* GsNat_HasPacketMarker: stmfd-only + helper(?, pool, 6) == 0 bool tail.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r1, [pool]; mov r2, #6
 *     bl memcmp(arg, pool, 6)
 *     cmp r0, #0; moveq r0, #1; movne r0, #0
 *     pop
 */
extern int memcmp(const void *left, const void *right, unsigned int count);

int GsNat_HasPacketMarker(const unsigned char *arg) {
    return memcmp(arg, gGsNatPacketMarker, 6) == 0;
}
