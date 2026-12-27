#include "../game/ov002_field.h"

extern int Ov002_TriggerSavedStandbyEffect(int player, int area, int effectId);

int Ov002_StandbyCard6287TurnPlayer(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerSavedStandbyEffect(turnPlayer, GRAVE, 0x188f);
}
