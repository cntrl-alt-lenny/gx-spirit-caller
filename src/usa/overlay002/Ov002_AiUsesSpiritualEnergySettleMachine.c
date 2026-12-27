#include "../game/ov002_ai.h"

extern int Ov002_CountFaceUpMonstersWhere(unsigned int player, int (*fn)(int));
extern int Ov002_CountHandExceptSource(Ov002Effect *, unsigned int bit);
extern int Card_IsSpirit(int id);

int Ov002_AiUsesSpiritualEnergySettleMachine(Ov002Effect *effect) {
    if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsSpirit) != 0) {
        return Ov002_CountHandExceptSource(effect, effect->player) > 1;
    }
    return 0;
}
