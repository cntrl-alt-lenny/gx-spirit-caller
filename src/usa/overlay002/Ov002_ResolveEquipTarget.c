#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern void func_ov002_021d5c58(int player, int source, int target);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern int Ov002_CanChangeControl(int self, int idx, int id);
extern void Ov002_RequestChangeControl(int player, int slot);

/* The original copy must still occupy the source slot. Recheck the target before linking it. */
int Ov002_ResolveEquipTarget(Ov002Effect *effect) {
    int target;
    int targetPlayer, targetSlot;

    target = Ov002_GetTargetSlot(effect, 0);
    targetPlayer = target & 0xff;
    targetSlot = ((u16)target >> 8) & 0xff;
    if (effect->copy != COPY(SLOT(effect->player, effect->slot).card)) {
        return 0;
    }
    if (!Ov002_IsTargetStillThere(effect, 0, 0) || !Ov002_MeetsEquipRules(effect, targetPlayer,
            targetSlot)) {
        effect->sendToGrave = 1;
        return 0;
    }
    if (Card_GetType(effect->id) == CARD_TYPE_TRAP && effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    func_ov002_021d5c58(effect->player, (u16)((u8)effect->player | ((u8)effect->slot << 8)),
            target & 0xffff);
    switch (effect->id) {
    case CARD_7_COMPLETED:
    case SCROLL_OF_BEWITCHMENT:
        Ov002_QueueSetSlotCounter(effect->player, effect->slot, effect->targets[1]);
        break;
    case SNATCH_STEAL:
    case FALLING_DOWN:
        if (!effect->effectNegated && targetPlayer != effect->player && !func_ov002_021c1d64(effect,
                targetPlayer, targetSlot) && Ov002_CanChangeControl(targetPlayer, targetSlot,
                effect->id)) {
            Ov002_RequestChangeControl(targetPlayer, targetSlot);
        }
        break;
    }
    return 0;
}
