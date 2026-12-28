#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot);

/* The first target is an equip card. Fits a monster it could move to, other than the one it is on
 * now; nothing fits if it is on none. */
int Ov002_FitsNewEquipTarget(Ov002Effect *effect, int player, int slot) {
    int equipPlayer, equipSlot;
    int equippedOn;
    int target;

    equipPlayer = Ov002_GetTargetSlot(effect, 0) & 0xff;
    /* Keep the halfword conversion before extracting the high byte. */
    target = Ov002_GetTargetSlot(effect, 0);
    equipSlot = ((u16)target >> 8) & 0xff;

    equippedOn = Ov002_GetEquippedSlot(equipPlayer, equipSlot);

    if (!Ov002_CanTargetSlot(effect, player, slot)) {
        return 0;
    }
    if (equippedOn != NO_LINK && equippedOn != (u16)((u8)player | ((u8)slot << 8))) {
        if (Ov002_CanRetargetEquip(equipPlayer, equipSlot, player, slot) != 0) {
            return 1;
        }
    }
    return 0;
}
