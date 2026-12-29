#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_prediction.h"

int Ov002_AiUsesCard6414(Ov002Effect *effect, Ov002Effect *previous) {
    int player, slot;

    if (Ov002_AiCanPayDiscard(effect, previous) == 0) {
        return 0;
    }
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov002_EffectFitsSlot(effect, player, slot) != 0) {
                if (Ov002_AiScoreAttackAgainst2000(player, slot) >= 500) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
