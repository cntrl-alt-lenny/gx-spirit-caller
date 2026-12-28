/* Ov002_CanSpecialSummon: thunk — tail-call Ov002_CanSpecialSummonExceptSource with r1=0x0.
 *
 *     ldr ip, =
 *     mov r1, #0x0
 *     bx  ip
 */

extern int Ov002_CanSpecialSummonExceptSource(int player, int sourceId);

int Ov002_CanSpecialSummon(int player) {
    return Ov002_CanSpecialSummonExceptSource(player, 0x0);
}
