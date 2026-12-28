/* Ov002_CanActivateTornadoWall: thunk — `Ov002_IsFieldSpell` with r0 = 0x10f4.
 *
 *     ldr ip, =Ov002_IsFieldSpell
 *     ldr r0, =0x10f4
 *     bx  ip
 *
 * 3 insns + 2 pool words = 0x14 bytes. 0x10f4 not encodable as
 * rot-8 immediate, so mwcc loads via pool.
 */

extern int Ov002_IsFieldSpell(int cardId);

int Ov002_CanActivateTornadoWall(int _unused, int b, int c, int d) {
    return Ov002_IsFieldSpell(0x10f4);
}
