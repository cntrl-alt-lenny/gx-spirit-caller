#include "../game/ov002_effect_steps.h"

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);

int Ov002_ResolveNegateAndMarkSpellOrTrap(Ov002Effect *unusedEffect, Ov002Effect *previous) {
    previous->effectNegated = 1;
    Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    if (previous->slot >= MONSTER_SLOTS && previous->slot <= FIELD_SLOT) {
        int player = previous->player;
        int idx = previous->slot;
        char *row = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player);
        Ov002CardWord *w = (Ov002CardWord *)(row + 0x30 + idx * (int)sizeof(Ov002Slot));
        if (w->player + (w->index << 1) == previous->copy) {
            Ov002_QueueAddSlotEffect(player, idx, EFFECT_KEY_NEGATED_BACK_ROW, 3, 0);
        }
    }
    return 0;
}
