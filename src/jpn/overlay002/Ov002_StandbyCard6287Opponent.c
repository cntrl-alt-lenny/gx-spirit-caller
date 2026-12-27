#include "../game/ov002_field.h"

extern int Ov002_TriggerSavedStandbyEffect(int player, int area, int effectId);

int Ov002_StandbyCard6287Opponent(int turnPlayer) {
    return Ov002_TriggerSavedStandbyEffect(1 - turnPlayer, GRAVE, 0x188f);
}
