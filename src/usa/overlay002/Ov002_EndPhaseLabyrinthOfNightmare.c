#include "game/ov002_effect_cards.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseLabyrinthOfNightmare(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(LABYRINTH_OF_NIGHTMARE);
}
