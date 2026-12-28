/* GsNat_HasPacketMarker: stmfd-only + helper(?, pool, 6) == 0 bool tail.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r1, [pool]; mov r2, #6
 *     bl memcmp(arg, pool, 6)
 *     cmp r0, #0; moveq r0, #1; movne r0, #0
 *     pop
 */
extern char gGsNatPacketMarker[];
extern int memcmp(int left, char *right, int count);

int GsNat_HasPacketMarker(int arg) {
    return memcmp(arg, gGsNatPacketMarker, 6) == 0;
}
