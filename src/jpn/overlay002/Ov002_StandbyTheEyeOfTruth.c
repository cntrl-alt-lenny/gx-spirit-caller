#include "../game/ov002_tables.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_StandbyTheEyeOfTruth(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, THE_EYE_OF_TRUTH);
}
