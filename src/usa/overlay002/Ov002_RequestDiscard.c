#include "game/types.h"

enum { MONSTERS_ONLY = 0x1, OPPOSING_EFFECT = 0x2 };

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect) {
    u16 flags = 0;

    if (count == 0) {
        return;
    }

    if (monstersOnly != 0) {
        flags |= MONSTERS_ONLY;
    }
    if (opposingEffect != 0) {
        flags |= OPPOSING_EFFECT;
    }

    Ov002_StartPlayerRequest(player, 1, (u16)count, flags);
}
