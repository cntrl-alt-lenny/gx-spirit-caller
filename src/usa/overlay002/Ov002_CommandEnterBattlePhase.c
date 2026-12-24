/* Ov002_CommandEnterBattlePhase: thunk — tail-call Ov002_EnterPhase with r0=0x3.
 *
 *     ldr ip, =
 *     mov r0, #0x3
 *     bx  ip
 */

extern void Ov002_EnterPhase(int a);

void Ov002_CommandEnterBattlePhase(void) {
    Ov002_EnterPhase(0x3);
}
