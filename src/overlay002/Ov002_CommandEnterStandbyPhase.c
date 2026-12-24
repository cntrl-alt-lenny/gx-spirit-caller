/* Ov002_CommandEnterStandbyPhase: thunk — tail-call Ov002_EnterPhase with r0=0x1.
 *
 *     ldr ip, =
 *     mov r0, #0x1
 *     bx  ip
 */

extern void Ov002_EnterPhase(int a);

void Ov002_CommandEnterStandbyPhase(void) {
    Ov002_EnterPhase(0x1);
}
