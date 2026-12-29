#include "game/card_ids.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseCelestialTransformation(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, CELESTIAL_TRANSFORMATION);
}
