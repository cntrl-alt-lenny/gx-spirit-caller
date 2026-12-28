#include "../game/ov002_effects.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all);
extern void Ov002_QueueLinkSlots(int player, unsigned short source, unsigned short target, int kind);

/* Moves the link of an equip card to another slot and keeps its kind. Both arguments hold the
 * player in the low byte and the slot in the high byte. */
void Ov002_ChangeEquipTarget(u16 equip, u16 target) {
    int player = (u8)equip;
    int slot = (equip >> 8) & 0xff;
    int kind;
    int oldTarget = Ov002_GetEquippedSlot(player, slot);

    if (oldTarget == NO_LINK) {
        kind = FIRST_ATTACHMENT_KIND;
    } else {
        int oldPlayer = (u8)oldTarget;
        int oldSlot = (oldTarget >> 8) & 0xff;

        kind = Ov002_GetSlotLinkKind(oldPlayer, oldSlot, player, slot);
        Ov002_QueueRemoveSlotEffectByPair(oldPlayer, oldSlot, equip, 1);
    }
    Ov002_QueueLinkSlots(player, equip, target, kind);
}
