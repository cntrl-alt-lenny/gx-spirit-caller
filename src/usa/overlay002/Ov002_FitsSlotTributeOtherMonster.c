#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_FitsSlotTributeOtherMonster(Ov002Effect *effect, int player, int targetSlot) {
    Ov002CardWord *slot;

    if (Ov002_CanTribute(effect->player, player, targetSlot) == 0) {
        return 0;
    }
    slot = &SLOT(player, targetSlot).card;
    return effect->copy != COPY_AT(slot);
}
