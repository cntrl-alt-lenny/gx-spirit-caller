#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlots(Ov002Effect *effect);

int Ov002_AiUsesThunderCrash(Ov002Effect *effect) {
    int targets = Ov002_CountFittingSlots(effect);
    int opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;

    return opponentLife <= targets * 300;
}
