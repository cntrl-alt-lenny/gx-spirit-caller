#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiUsesMisfortune(Ov002Effect *effect) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    int opponent = 1 - effect->player;
    int targetSlot = Ov002_AiPickSlotByScore(opponent, mask, Ov002_AiScoreByBaseAttack);

    if (targetSlot >= 0) {
        int half = Ov002_GetSlotBaseAttack(1 - effect->player, targetSlot) / 2;

        if (DUEL.players[(1 - effect->player) & 1].lifePoints <= half) {
            return 1;
        }
        if (half > 1000) {
            return 1;
        }
    }
    return 0;
}
