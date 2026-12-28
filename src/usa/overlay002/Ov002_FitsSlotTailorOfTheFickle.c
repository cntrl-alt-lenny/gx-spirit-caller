#include "../game/ov002_effect_steps.h"

extern int Ov002_IsEquipCardAt(int player, int slot, int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot);
int Ov002_FitsSlotTailorOfTheFickle(Ov002Effect *effect, int player, int idx) {
    int i, j, link;
    Ov002Slot *slot;
    if (idx < 5 || idx > 10) return 0;
    slot = &gOv002_Duel.players[player & 1].slots[idx];
    if (slot->card.id == 0) return 0;
    if (Ov002_IsEquipCardAt(player, idx, slot->card.id) == 0) return 0;
    link = Ov002_GetEquippedSlot(player, idx);
    if (link != 0xffff) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                if (link != (unsigned short)((unsigned char)i | ((unsigned char)j << 8))) {
                    if (Ov002_CanTargetSlot(effect, i, j) != 0) {
                        if (Ov002_CanRetargetEquip(player, idx, i, j) != 0) return 1;
                    }
                }
            }
        }
    }
    return 0;
}
