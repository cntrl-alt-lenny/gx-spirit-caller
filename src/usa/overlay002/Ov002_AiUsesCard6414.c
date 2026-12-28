#include "../game/ov002_ai.h"

extern int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_AiScoreAttackAgainst2000(int player, int slotIndex);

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
