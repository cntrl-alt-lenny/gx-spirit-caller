#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiCanWinWithHalfBaseAttack(Ov002Effect *effect) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    int index = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreByBaseAttack);

    if (index >= 0) {
        int value = Ov002_GetSlotBaseAttack(effect->player, index);
        if (DUEL.players[(1 - effect->player) & 1].lifePoints <= value / 2) {
            return 1;
        }
    }
    return 0;
}
