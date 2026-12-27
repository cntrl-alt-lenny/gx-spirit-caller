#include "game/types.h"

enum { MONSTERS_ONLY = 0x1, OPPOSING_EFFECT = 0x2, TRAPS_ONLY = 0x4, SPELLS_ONLY = 0x8 };

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestMagicDrainDiscard(int player, int count, int category, int opposingEffect) {
    u16 flags = 0;
    if (count == 0) {
        return;
    }
    if (category == 1) {
        flags |= MONSTERS_ONLY;
    }
    if (opposingEffect != 0) {
        flags |= OPPOSING_EFFECT;
    }
    if (category == 8) {
        flags |= TRAPS_ONLY;
    }
    if (category == 7) {
        flags |= SPELLS_ONLY;
    }
    Ov002_StartPlayerRequest(player, 1, (u16)count, flags);
}
