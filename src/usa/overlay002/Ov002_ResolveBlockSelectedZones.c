#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Stores the chosen zones in this slot's counter, as bit zone + 16 * side, and links the
 * player to the card. For Seismic Shockwave the side in the mask is always 1. */
int Ov002_ResolveBlockSelectedZones(Ov002Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;
    Ov002CardWord *card = &SLOT(player, slot).card;
    int mask, i;
    u16 source;

    if (effect->copy != COPY_AT(card)) {
        return 0;
    }
    mask = 0;
    for (i = 0; i < effect->choiceCount; i++) {
        u16 target = effect->targets[i];
        u8 zone = target >> 8;
        u8 side = target & 0xff;
        if (effect->id == SEISMIC_SHOCKWAVE) {
            side = 1;
        }
        mask |= 1 << (zone + (side << 4));
    }
    Ov002_QueueSetSlotCounter(player, slot, mask);
    player = effect->player;
    source = (u8)player | ((u8)effect->slot << 8);
    Ov002_AddPlayerEffect(player, source, 6, 0);
    return 0;
}
