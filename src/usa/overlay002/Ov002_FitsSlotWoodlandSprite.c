#include "../game/ov002_chain.h"

extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);
extern int Ov002_CanSlotGoToGrave(int player, int index);

/* A back row card that is attached to the monster with this effect and can go to the grave. */
int Ov002_FitsSlotWoodlandSprite(Ov002Effect *effect, int player, int slot) {
    if (slot < FIRST_BACK_ROW) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_HasAttachmentFromSlot(player, slot, effect->player, effect->slot) == 0) {
        return 0;
    }
    return Ov002_CanSlotGoToGrave(player, slot) != 0;
}
