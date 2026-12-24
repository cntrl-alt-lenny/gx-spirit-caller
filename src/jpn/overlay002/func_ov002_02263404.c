/* func_ov002_02263404: thunk — `Ov002_ScanBothMonsterEffects` with r1 = 0x1a21.
 *
 *     ldr ip, =Ov002_ScanBothMonsterEffects
 *     ldr r1, =0x1a21
 *     bx  ip
 *
 * 3 insns + 2 pool words = 0x14 bytes. 0x1a21 not encodable as
 * rot-8 immediate, so mwcc loads via pool.
 */

extern int Ov002_ScanBothMonsterEffects(int a, int b);

int func_ov002_02263404(int a, int _unused, int c, int d) {
    return Ov002_ScanBothMonsterEffects(a, 0x1a21);
}
