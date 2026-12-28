#include "../game/ov002_ai.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Card_IsSpecialSummonOnly(int card);

int Ov002_AiUsesBeastSoulSwap(Ov002Effect *effect) {
    int i;

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Ov002_EffectFitsSlot(effect, effect->player, i) != 0) {
            if (((DUEL.players[effect->player & 1].slots[i].flags >> 22) & 1) +
                    ((DUEL.players[effect->player & 1].slots[i].flags >> 23) & 1) != 0) {
                if (Card_IsSpecialSummonOnly(DUEL.players[effect->player &
                        1].slots[i].card.id) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
