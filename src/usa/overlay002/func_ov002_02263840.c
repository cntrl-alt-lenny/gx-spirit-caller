/* func_ov002_02263840: thunk — `Ov002_ScanPlayerMonsterEffects` with r1 = 0x1644.
 *
 *     ldr ip, =Ov002_ScanPlayerMonsterEffects
 *     ldr r1, =0x1644
 *     bx  ip
 *
 * 3 insns + 2 pool words = 0x14 bytes. 0x1644 not encodable as
 * rot-8 immediate, so mwcc loads via pool.
 */

extern int Ov002_ScanPlayerMonsterEffects(int a, int b);

int func_ov002_02263840(int a, int _unused, int c, int d) {
    return Ov002_ScanPlayerMonsterEffects(a, 0x1644);
}
