#include "game/ov002_effect_cards.h"
#include "../game/ov002_tables.h"
#include "../game/ov002_events.h"

int Ov002_StandbyJamBreedingMachine(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, JAM_BREEDING_MACHINE);
}
