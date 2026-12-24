/* Ov002_CommandEnterEndPhase: thunk — tail-call Ov002_EnterPhase with r0=0x5.
 *
 *     ldr ip, =
 *     mov r0, #0x5
 *     bx  ip
 */

extern void Ov002_EnterPhase(int a);

void Ov002_CommandEnterEndPhase(void) {
    Ov002_EnterPhase(0x5);
}
