#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveLinkTargetToActiveMonster(Ov002Effect *effect) {
    int out;
    Ov002CardWord *slot = &SLOT(effect->player, effect->slot).card;

    if (effect->copy != COPY_AT(slot)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &out)) {
        int hi = (int)(unsigned short)out >> 8;
        int player = out & 0xff;
        int row = hi & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, row)) {
            Ov002_QueueAddSlotEffect(player, row, (unsigned short)((unsigned char)effect->player |
                    ((unsigned char)effect->slot << 8)), 0x106, 0);
        }
    }
    return 0;
}
