#include "../game/ov002_field.h"
#include "game/card_ids.h"

extern int Ov002_TriggerSavedStandbyEffect(int player, int area, int effectId);

int Ov002_StandbySacredPhoenixOfNephthys(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerSavedStandbyEffect(turnPlayer, GRAVE, SACRED_PHOENIX_OF_NEPHTHYS);
}
