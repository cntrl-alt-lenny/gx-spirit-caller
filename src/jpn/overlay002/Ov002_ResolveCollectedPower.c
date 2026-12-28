#include "../game/ov002_effect_steps.h"

extern int Ov002_IsEquipCardAt(int player, int slot, int id);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot);
extern void Ov002_ChangeEquipTarget(u16 equip, u16 target);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* Moves the equip cards that may go to the target there, one at each call. One with flag bit 1 or 2
 * set is not moved; if it is the card of the previous link, that link gets this target instead.
 * Those that may not go there are kept in targets[1] and targets[2], a slot mask for each player,
 * and their destruction is asked for at the end. */
int Ov002_ResolveCollectedPower(Ov002Effect *effect, Ov002Effect *previous) {
    int target, targetPlayer, targetSlot, i, player, slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        targetPlayer = target & 0xff;
        targetSlot = ((int)(u16)target >> 8) & 0xff;
        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN:
            effect->targets[1] = 0;
            effect->targets[2] = 0;
            Ov002_BeginEventGroup();
            return 0x7f;
        case 0x7f:
            for (i = 0; i < 2; i++) {
                player = DUEL.turnPlayer ^ i;
                for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
                    if (DUEL.players[player & 1].slots[slot].card.id &&
                            Ov002_IsEquipCardAt(player, slot,
                                    DUEL.players[player & 1].slots[slot].card.id) &&
                            !Ov002_GetSlotLinkKind(targetPlayer, targetSlot, player, slot)) {
                        if (Ov002_CanRetargetEquip(player, slot, targetPlayer, targetSlot)) {
                            u32 flags = DUEL.players[player & 1].slots[slot].flags;

                            if (((flags >> 1) | (flags >> 2)) & 1) {
                                if (player == previous->player && slot == previous->slot) {
                                    previous->targets[0] = effect->targets[0];
                                }
                            } else {
                                Ov002_ChangeEquipTarget((u16)((u8)player | ((u8)slot << 8)),
                                        target & 0xffff);
                                return 0x7f;
                            }
                        } else {
                            (&effect->targets[1])[player] |= 1 << slot;
                        }
                    }
                }
            }
            return 0x7e;
        case 0x7e:
            Ov002_DestroySlots(effect, effect->targets[1] | (effect->targets[2] << 16));
            Ov002_EndEventGroup();
            return 0;
        }
    }
    return 0;
}
