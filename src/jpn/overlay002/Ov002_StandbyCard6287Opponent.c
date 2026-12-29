#include "../game/ov002_tables.h"
#include "../game/ov002_field.h"
#include "../game/ov002_events.h"

int Ov002_StandbyCard6287Opponent(int turnPlayer) {
    return Ov002_TriggerSavedStandbyEffect(1 - turnPlayer, GRAVE, 0x188f);
}
