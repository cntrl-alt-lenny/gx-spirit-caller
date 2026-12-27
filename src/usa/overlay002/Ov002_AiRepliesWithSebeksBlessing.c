#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai.h"

extern int Ov002_AiRateLifeGain(int player);

int Ov002_AiRepliesWithSebeksBlessing(Ov002AmountEffect *effect) {
    if (Ov002_AiRateLifeGain(effect->player) >= 2) {
        return 1;
    }
    if (DUEL.players[effect->player & 1].lifePoints <= 1000 || effect->amount >= 1500) {
        return 1;
    }
    return 0;
}
