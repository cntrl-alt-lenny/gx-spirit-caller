#include "../game/ov002_effect_steps.h"

extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int);

int Ov002_CanActivateSendMonsterForAttackLimit(Ov002Effect *effect) {
    u32 i;
    int best = -1;
    int id, value;
    int j;

    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            id = DUEL.players[effect->player & 1].hand[i].id;
            value = Card_GetAttackOrUnknown(id);
            if (Card_IsMonster(id) != 0 && best < value && value != 0xffff) {
                if (Ov002_GoesToGrave(DUEL.players[effect->player & 1].hand[i].index * 2 +
                        DUEL.players[effect->player & 1].hand[i].player) != 0) {
                    best = value;
                }
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    if (best < 0) {
        return 0;
    }
    effect->targets[2] = best;
    for (j = 0; j <= 4; j++) {
        if (Ov002_EffectFitsSlot((int)effect, 1 - effect->player, j) != 0) {
            return 2;
        }
    }
    return 0;
}
