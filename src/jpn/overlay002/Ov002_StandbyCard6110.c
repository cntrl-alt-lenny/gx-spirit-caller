#include "../game/ov002_tables.h"
#include "../game/ov002_field.h"
#include "../game/ov002_events.h"

int Ov002_StandbyCard6110(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerSavedStandbyEffect(turnPlayer, GRAVE, 0x17de);
}
