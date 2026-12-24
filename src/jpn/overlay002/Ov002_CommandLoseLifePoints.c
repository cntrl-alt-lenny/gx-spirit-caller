/* Ov002_CommandLoseLifePoints: thunk — tail-call Ov002_ChangeLifePoints with r0=0x0.
 *
 *     ldr ip, =
 *     mov r0, #0x0
 *     bx  ip
 */

extern void Ov002_ChangeLifePoints(int a);

void Ov002_CommandLoseLifePoints(void) {
    Ov002_ChangeLifePoints(0x0);
}
