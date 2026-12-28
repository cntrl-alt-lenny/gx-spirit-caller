#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern void Ov002_ChangeEquipTarget(u16 equip, u16 target);

/* Moves the first target, an equip card, onto the second target. */
int Ov002_ResolveTailorOfTheFickle(Ov002Effect *effect) {
    int monster, equip;
    int equipPlayer, equipSlot, monsterPlayer, monsterSlot;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &equip) &&
            Ov002_IsTargetStillThere(effect, 1, &monster)) {
        equipPlayer = (u8)equip;
        equipSlot = (u8)((u16)equip >> 8);
        monsterPlayer = (u8)monster;
        monsterSlot = (u8)((u16)monster >> 8);
        if (!Ov002_EffectStillFitsSlot(effect, equipPlayer, equipSlot)) {
            return 0;
        }
        if (!Ov002_CanRetargetEquip(equipPlayer, equipSlot, monsterPlayer, monsterSlot)) {
            return 0;
        }
        if (Ov002_GetEquippedSlot(equipPlayer, equipSlot) == monster) {
            return 0;
        }
        if (Ov002_GetEquippedSlot(equipPlayer, equipSlot) != 0xffff) {
            Ov002_ChangeEquipTarget((u16)equip, (u16)monster);
        }
    }
    return 0;
}
