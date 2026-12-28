#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int player);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* This copy is among the removed cards, and the player has no effect 0x16be with its number. */
int Ov002_CanActivateReturnUnmarkedRemovedSelf(Ov002Effect *effect) {
    u16 location;

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    location = (u16)Ov002_FindCard(effect->copy);
    if (((location >> 8) & 0xff) != REMOVED) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(effect->player, PLAYER_EFFECTS, 0x16be, effect->copy) == 0) {
        return 1;
    }
    return 0;
}
