/* Ov002_CommandGainLifePoints: thunk — tail-call Ov002_ChangeLifePoints with r0=0x1.
 *
 *     ldr ip, =
 *     mov r0, #0x1
 *     bx  ip
 */

extern void Ov002_ChangeLifePoints(int a);

void Ov002_CommandGainLifePoints(void) {
    Ov002_ChangeLifePoints(0x1);
}
