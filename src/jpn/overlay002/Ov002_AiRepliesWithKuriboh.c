#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai.h"

int Ov002_AiRepliesWithKuriboh(Ov002AmountEffect *effect) {
    u32 value = effect->amount;
    u32 lifePoints = (u32)DUEL.players[effect->player & 1].lifePoints;

    if (value >= lifePoints) {
        return 1;
    }
    return value >= 1500;
}
