#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void func_ov002_021d92f0(unsigned int bit, unsigned int multi, int sentinel);

int Ov002_ResolveRemoveOneSelfCounter(Ov002Effect *effect) {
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
    func_ov002_021d92f0(effect->player, effect->slot, ~0);
    return 0;
}
