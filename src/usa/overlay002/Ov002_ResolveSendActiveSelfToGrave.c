#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_SendSlotToGraveByCardId(unsigned int bit, unsigned int slot, int, int);

int Ov002_ResolveSendActiveSelfToGrave(Ov002Effect *effect) {
    char *rowBase = ((char *)&DUEL) + (effect->player & 1) * (int)sizeof(Ov002Player) + 0x30;
    Ov002CardWord *row = (Ov002CardWord *)(rowBase + effect->slot * (int)sizeof(Ov002Slot));
    if (effect->copy != COPY_AT(row)) {
        return 0;
    }
    if (*(unsigned short *)((char *)data_ov002_022cf0c4 + (effect->player & 1) *
            (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot)) == 0) {
        return 0;
    }
    Ov002_SendSlotToGraveByCardId(effect->player, effect->slot, 0, 0);
    return 0;
}
