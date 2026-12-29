#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

int Ov002_LacksSetBlockingPlayerEffect(int arg) {
    return Ov002_SlotHasEffect(arg, PLAYER_EFFECTS, 0x1a1b) == 0;
}
