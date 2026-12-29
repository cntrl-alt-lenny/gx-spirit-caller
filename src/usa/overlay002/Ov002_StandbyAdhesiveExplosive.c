#include "../game/ov002_tables.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_StandbyAdhesiveExplosive(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, ADHESIVE_EXPLOSIVE);
}
