#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueWait(int threshold);

#define PROTECTS_TRAPS 0x10     /* unk4 of an effect: see Ov002_CanMoveSlotByEffect */

/* Reply to an effect of the other player that destroys Spell or Trap Cards. The set Trap Cards in
 * question are shown and set again, and the previous effect is marked PROTECTS_TRAPS. If it has one
 * target and that is a Trap Card, this card is destroyed. */
int Ov002_ResolveTrapProtection(Ov002Effect *effect, Ov002Effect *previous) {
    int target;
    int player, slot, id, i;
    int ownSlot;
    Ov002Player *row;

    if (effect->effectNegated) {
        return 0;
    }
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    ownSlot = effect->slot;
    row = &DUEL.players[effect->player & 1];
    if (effect->copy != COPY(row->slots[ownSlot].card)) {
        return 0;
    }
    switch (previous->id) {
    case REAPER_OF_THE_CARDS:
    case TRAP_MASTER:
    case REMOVE_TRAP:
    case MYSTICAL_SPACE_TYPHOON:
    case GUST:
    case DRIVING_SNOW:
    case NOBLEMAN_OF_EXTERMINATION:
    case 0x149b:
    case 0x16b8:
        Ov002_IsTargetStillThere(previous, 0, &target);
        player = target & 0xff;
        slot = ((int)(u16)target >> 8) & 0xff;
        id = (u16)DUEL.players[player & 1].slots[(short)slot].card.id;
        if (id == 0) {
            return 0;
        }
        if (player == effect->player && slot == effect->slot) {
            return 0;
        }
        if (Card_GetType(id) == CARD_TYPE_TRAP) {
            if (DUEL.players[player & 1].slots[(short)slot].faceUp == 0) {
                Ov002_QueueFlipCardDisplay(player, slot, 1);
                Ov002_QueueSendCardId(effect->player, id);
                Ov002_QueueWait(30);
                Ov002_QueueFlipCardDisplay(player, slot, 0);
            }
            Ov002_DestroySlot(effect, effect->player, effect->slot);
        }
        previous->copyFlags |= PROTECTS_TRAPS;
        return 0;
    case GREENKAPPA:
        for (i = 0; i < 2; i++) {
            int slotOffset, targetId;
            int targetPlayer;
            u8 targetSlot;
            u32 base;
            Ov002_IsTargetStillThere(previous, i, &target);
            targetPlayer = target & 0xff;
            targetSlot = (int)(u16)target >> 8;
            slotOffset = (short)targetSlot * (int)sizeof(Ov002Slot);
            base = (u32)&DUEL.players[targetPlayer & 1];
            targetId = (u16)((Ov002Slot *)((char *)base + slotOffset + 0x30))->card.id;
            if (targetId && Card_GetType(targetId) == CARD_TYPE_TRAP &&
                    *(u16 *)(base + slotOffset + 0x38) == 0) {      /* faceUp */
                Ov002_QueueFlipCardDisplay(targetPlayer, targetSlot, 1);
                Ov002_QueueSendCardId(effect->player, targetId);
                Ov002_QueueWait(30);
                Ov002_QueueFlipCardDisplay(targetPlayer, targetSlot, 0);
            }
        }
        previous->copyFlags |= PROTECTS_TRAPS;
        return 0;
    case HARPIES_FEATHER_DUSTER:
    case 0x131b:
    case 0x131c:
    case 0x1321: {
        Ov002Player *players = DUEL.players;
        for (i = FIRST_BACK_ROW; i <= FIELD_SLOT; i++) {
            id = (u16)players[effect->player & 1].slots[i].card.id;
            if (id && Card_GetType(id) == CARD_TYPE_TRAP &&
                    players[effect->player & 1].slots[i].faceUp == 0) {
                Ov002_QueueFlipCardDisplay(effect->player, i, 1);
                Ov002_QueueSendCardId(effect->player, id);
                Ov002_QueueWait(30);
                Ov002_QueueFlipCardDisplay(effect->player, i, 0);
            }
        }
        previous->copyFlags |= PROTECTS_TRAPS;
        return 0;
    }
    }
    return 0;
}
