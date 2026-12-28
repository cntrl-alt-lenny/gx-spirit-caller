#include "../game/ov002_effect_steps.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_ResolveUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveUnionOrTurnEquippedMonster(Ov002Effect *effect, Ov002Effect *previous) {
    int player, idx, result;
    Ov002CardWord *slot;

    if (effect->targets[2] == 2) {
        player = effect->player;
        idx = effect->slot;
        slot = &SLOT(player, idx).card;
        if (effect->copy != COPY_AT(slot)) {
            return 0;
        }
        result = Ov002_GetEquippedSlot(player, idx);
        Ov002_TryChangePosition(effect, result & 0xff, (((unsigned short)result) >> 8) & 0xff, 0,
                0);
        return 0;
    }
    return Ov002_ResolveUnionEquipOrSummon(effect, previous);
}
