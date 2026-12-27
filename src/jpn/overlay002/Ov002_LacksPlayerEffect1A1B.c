#include "game/ov002_areas.h"

/* Ov002_LacksPlayerEffect1A1B: helper-call + bool-inverse. Returns 1 iff helper
 * returns 0.
 */

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_LacksPlayerEffect1A1B(int arg) {
    return Ov002_SlotHasEffect(arg, PLAYER_EFFECTS, 0x1a1b) == 0;
}
