#include "../game/ov002_summon_rules.h"

/* Ov002_CanSpecialSummon: thunk — tail-call Ov002_CanSpecialSummonExceptSource with r1=0x0.
 *
 *     ldr ip, =
 *     mov r1, #0x0
 *     bx  ip
 */

int Ov002_CanSpecialSummon(int player) {
    return Ov002_CanSpecialSummonExceptSource(player, 0x0);
}
