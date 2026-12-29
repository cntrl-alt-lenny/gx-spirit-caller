#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

int Ov002_AiUsesCreatureSwap(Ov002Effect *effect) {
    int i;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        Ov002Slot *slots = DUEL.players[effect->player & 1].slots;
        if (slots[i].card.id) {
            if (Ov002_AiScoreCreatureSwapTarget(effect->player, i) != 0) {
                return 1;
            }
        }
    }
    if (Ov002_CountMonsters(1 - effect->player) == 1) {
        if (Ov002_AiCompareBoards(effect->player) < 0) {
            return 1;
        }
    }
    return 0;
}
