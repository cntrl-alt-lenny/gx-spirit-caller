#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_AddPlayerEffect(int player, int, int, int);

int func_ov002_0221e0a4(Ov002Effect *effect) {
    int player = effect->player;
    int idx = effect->slot;
    Ov002CardWord *row = &SLOT(player, idx).card;
    int mask, i;
    u16 packed;

    if (effect->copy != COPY_AT(row)) {
        return 0;
    }
    mask = 0;
    for (i = 0; i < effect->unk7; i++) {
        u16 entry = effect->targets[i];
        u8 hi = entry >> 8;
        u8 lo = entry & 0xff;
        if (effect->id == SEISMIC_SHOCKWAVE) {
            lo = 1;
        }
        mask |= 1 << (hi + (lo << 4));
    }
    Ov002_QueueSetSlotCounter(player, idx, mask);
    player = effect->player;
    packed = (u8)player | ((u8)effect->slot << 8);
    Ov002_AddPlayerEffect(player, packed, 6, 0);
    return 0;
}
