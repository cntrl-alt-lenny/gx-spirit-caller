#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiUsesMesmericControl(Ov002Effect *effect) {
    int i;
    int bestAttack;

    if (Ov002_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, MESMERIC_CONTROL) == 0) {
        bestAttack = Ov002_AiGetBestMonsterStat(effect->player, effect->player, -1, 1, 0);
        for (i = 0; i < MONSTER_SLOTS; i++) {
            int opponent = 1 - effect->player;
            if (DUEL.players[opponent & 1].slots[i].card.id != 0 && DUEL.players[opponent &
                    1].slots[i].battlePosition == 0) {
                if (Ov002_GetSlotAttack(opponent, i) < bestAttack) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
