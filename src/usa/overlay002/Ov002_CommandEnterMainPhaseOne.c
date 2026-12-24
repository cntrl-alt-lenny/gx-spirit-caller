/* Ov002_CommandEnterMainPhaseOne: thunk — tail-call Ov002_EnterPhase with r0=0x2.
 *
 *     ldr ip, =
 *     mov r0, #0x2
 *     bx  ip
 */

extern void Ov002_EnterPhase(int a);

void Ov002_CommandEnterMainPhaseOne(void) {
    Ov002_EnterPhase(0x2);
}
