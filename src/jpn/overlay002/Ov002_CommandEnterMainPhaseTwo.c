/* Ov002_CommandEnterMainPhaseTwo: thunk — tail-call Ov002_EnterPhase with r0=0x4.
 *
 *     ldr ip, =
 *     mov r0, #0x4
 *     bx  ip
 */

extern void Ov002_EnterPhase(int a);

void Ov002_CommandEnterMainPhaseTwo(void) {
    Ov002_EnterPhase(0x4);
}
