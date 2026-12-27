#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

u32 Ov002_IsEffectCopyQueued(u32 player, u32 slot, u32 copy) {
    int i = 0;
    Ov002Effect *link;
    int linkCount = EFFECTS.count;
    u32 pendingCount;
    u32 j;
    Ov002Effect *pending;

    if (linkCount > 0) {
        link = LINKS;
        do {
            if (player == link->player && slot == link->slot && copy == link->copy) {
                return 1;
            }
            i++;
            link++;
        } while (i < linkCount);
    }
    pending = EFFECTS.pending;
    pendingCount = EFFECTS.pendingCount;
    for (j = 0; j < pendingCount; j++, pending++) {
        if (player == pending->player && slot == pending->slot && copy == pending->copy) {
            return 1;
        }
    }
    return 0;
}
