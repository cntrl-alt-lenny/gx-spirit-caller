/* func_ov002_022644fc: tail-call into Ov002_ScanPlayerBackRowEffects(1 - a, 0x1540).
 *
 *     ldr ip, .L_0226450c
 *     rsb r0, r0, #0x1                    ; r0 = 1 - a
 *     mov r1, #0x1540
 *     bx  ip
 *  .L_0226450c: .word Ov002_ScanPlayerBackRowEffects
 */

extern int Ov002_ScanPlayerBackRowEffects(int a, int b);

int func_ov002_022644fc(int a) {
    return Ov002_ScanPlayerBackRowEffects(1 - a, 0x1540);
}
