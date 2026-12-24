/* func_ov002_021ae7a8: thunk — tail-call Ov002_IsScreenCommandBusy with r0=0x31
 * (and r1, r2, r3 passed through from caller).
 *
 *     ldr ip, .L_021ae7b4
 *     mov r0, #0x31
 *     bx  ip
 * .L_021ae7b4: .word Ov002_IsScreenCommandBusy
 */

extern int Ov002_IsScreenCommandBusy(int arg);

int func_ov002_021ae7a8(void) {
    return Ov002_IsScreenCommandBusy(0x31);
}
