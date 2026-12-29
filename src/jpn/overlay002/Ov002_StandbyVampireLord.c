#include "../game/ov002_tables.h"
#include "../game/ov002_field.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_StandbyVampireLord(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerSavedStandbyEffect(turnPlayer, GRAVE, VAMPIRE_LORD);
}
