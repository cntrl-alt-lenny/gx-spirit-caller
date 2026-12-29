#include "game/card_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseManticoreOfDarkness(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerEndPhaseGraveEffect(turnPlayer, MANTICORE_OF_DARKNESS);
}
