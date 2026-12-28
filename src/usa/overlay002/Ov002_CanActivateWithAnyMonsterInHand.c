#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);

int Ov002_CanActivateWithAnyMonsterInHand(Ov002Effect *effect, Ov002Effect *unusedContext) {
    u32 i;

    for (i = 0; i < DUEL.players[effect->player & 1].handCount; i++) {
        if (Card_IsMonster(DUEL.players[effect->player & 1].hand[i].id) != 0) {
            return 1;
        }
    }
    return 0;
}
