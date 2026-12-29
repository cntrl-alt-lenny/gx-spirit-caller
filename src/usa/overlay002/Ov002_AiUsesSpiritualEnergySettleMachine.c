#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"

extern int Card_IsSpirit(int id);

int Ov002_AiUsesSpiritualEnergySettleMachine(Ov002Effect *effect) {
    if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsSpirit) != 0) {
        return Ov002_CountHandExceptSource(effect, effect->player) > 1;
    }
    return 0;
}
