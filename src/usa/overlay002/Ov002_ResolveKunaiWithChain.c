#include "../game/ov002_effect_steps.h"

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* targets[2] is the chosen effect: 1 turns an opposing attacker to defence, 2 equips an own
 * monster, any other value does both. If the card does not become an equip card it goes to the grave. */
int Ov002_ResolveKunaiWithChain(Ov002Effect *effect) {
    int player, slot;

    if (effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int target;

        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        if (effect->targets[2] != 2) {
            if (Ov002_IsTargetStillThere(effect, EFFECTS.targetIndex, &target)) {
                player = target & 0xff;
                slot = ((int)(u16)target >> 8) & 0xff;
                if (SLOT(player, (short)slot).card.id &&
                        SLOT(player, (short)slot).battlePosition == 0 && effect->player != player) {
                    Ov002_TryChangePosition(effect, player, slot, 0, 0);
                }
            }
            EFFECTS.targetIndex++;
        }
        return 0x7f;
    }
    case 0x7f: {
        int target;

        if (effect->targets[2] != 1 &&
                Ov002_IsTargetStillThere(effect, EFFECTS.targetIndex, &target)) {
            int targetPlayer, high, targetSlot;

            player = effect->player;
            slot = effect->slot;

            high = (int)(u16)target >> 8;
            targetPlayer = target & 0xff;
            targetSlot = high & 0xff;
            player = effect->player;
            slot = effect->slot;
            Ov002Slot *own = &SLOT(player, slot);

            if (COPY(own->card) == effect->copy) {
                if (SLOT(targetPlayer, targetSlot).card.id &&
                        SLOT(targetPlayer, targetSlot).faceUp != 0 && player == targetPlayer) {
                    Ov002_QueueEquipLink(player, (u16)((u8)player | ((u8)slot << 8)), (u16)target);
                    return 0x7e;
                }
            }
        }
        effect->sendToGrave = 1;
        return 0x7e;
    }
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
