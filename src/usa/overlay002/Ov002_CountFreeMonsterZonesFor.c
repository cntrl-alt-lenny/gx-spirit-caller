/* Ov002_CountFreeMonsterZonesFor: thunk — drop arg 0, pass arg 1 as new arg 0.
 *
 *     ldr ip, =
 *     mov r0, r1     ; new r0 = arg 1
 *     bx  ip
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern int Ov002_CountFreeMonsterZones(int a);

int Ov002_CountFreeMonsterZonesFor(int unused_a, int b) {
    return Ov002_CountFreeMonsterZones(b);
}
