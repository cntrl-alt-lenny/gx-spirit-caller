#include "../game/ov002_ai.h"

extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

int Ov002_AiUsesWaveMotionCannon(Ov002Effect *effect) {
    int count;

    if (effect->category == 0) {
        return 1;
    }
    count = Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot);
    if (DUEL.players[(1 - effect->player) & 1].lifePoints <= count * 1000) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(effect->player, effect->id, -1) > 1 && count >= 2) {
        return 1;
    }
    return 0;
}
