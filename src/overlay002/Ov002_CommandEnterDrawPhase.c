/* Ov002_CommandEnterDrawPhase: thunk — tail-call Ov002_EnterPhase with r0=0x0.
 *
 *     ldr ip, =
 *     mov r0, #0x0
 *     bx  ip
 */

extern void Ov002_EnterPhase(int a);

void Ov002_CommandEnterDrawPhase(void) {
    Ov002_EnterPhase(0x0);
}
