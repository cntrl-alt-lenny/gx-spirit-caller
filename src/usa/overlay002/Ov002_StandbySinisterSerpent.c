#include "game/card_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_tables.h"

int Ov002_StandbySinisterSerpent(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerUnusedStandbyGraveCard(turnPlayer, SINISTER_SERPENT);
}
