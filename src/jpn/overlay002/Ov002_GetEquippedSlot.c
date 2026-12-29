#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_GetEquippedSlot(int player, int slot) {
    Ov002Slot *source = &SLOT(player, slot);
    int targetPlayer, targetSlot;

    if (source->card.id == 0) {
        return NO_LINK;
    }

    for (targetPlayer = 0; targetPlayer < 2; targetPlayer++) {
        for (targetSlot = 0; targetSlot <= FIELD_SLOT; targetSlot++) {
            if (Ov002_GetSlotLinkKind(targetPlayer, targetSlot, player, slot) != 0) {
                return (unsigned short)((unsigned char)targetPlayer |
                                        ((unsigned char)targetSlot << 8));
            }
        }
    }
    return NO_LINK;
}
