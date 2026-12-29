#include "game/ov002_ai_cards.h"
#include "../game/ov002_field_counts.h"

int Ov002_HasFaceUpToonWorld(int arg) {
    return Ov002_FindFaceUpSpellOrTrap(arg, TOON_WORLD) >= 0;
}
