/* func_ov002_0226348c: thunk — tail-call Ov002_ScanBothMonsterEffects with r1=0x19c0.
 *
 *     ldr ip, =
 *     mov r1, #0x19c0
 *     bx  ip
 */

extern int Ov002_ScanBothMonsterEffects(int a, int b);

int func_ov002_0226348c(int a, int _unused, int c, int d) {
    return Ov002_ScanBothMonsterEffects(a, 0x19c0);
}
