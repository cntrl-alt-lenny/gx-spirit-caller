#include "../game/ov002_chain.h"

extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);

/* This test uses the first two target words as slot masks, one per player. */
int Ov002_EffectFitsUnmarkedSlot(void *effect, int player, int slot) {
    if (((Ov002Effect *)effect)->targets[player] & (1 << slot)) {
        return 0;
    }
    return Ov002_EffectStillFitsSlot(effect, player, slot);
}
