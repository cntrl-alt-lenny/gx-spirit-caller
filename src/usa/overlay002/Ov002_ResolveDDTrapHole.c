#include "../game/ov002_effect_steps.h"

extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);

/* Removes from play the targets that can still be destroyed. unk7 holds how many targets to
 * test. */
int Ov002_ResolveDDTrapHole(Ov002Effect *effect) {
    int i;
    int mask = 0;
    i = mask;
    int location;
    int player, slot;

    for (; i < effect->unk7; i++) {
        if (Ov002_IsTargetStillThere(effect, i, &location) == 0) {
            continue;
        }
        player = location & 0xff;
        slot = ((u16)location >> 8) & 0xff;
        if (DUEL.players[player & 1].slots[slot].card.id == 0) {
            continue;
        }
        if (Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0) {
            mask |= 1 << (slot + (player << 4));
        }
    }
    Ov002_RemoveSlotsFromPlay(effect, mask, 2);
    return 0;
}
