#include "game/ov002_ai_cards.h"
#include "../game/ov002_tables.h"
#include "../game/ov002_events.h"

int Ov002_StandbySnatchSteal(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, SNATCH_STEAL);
}
