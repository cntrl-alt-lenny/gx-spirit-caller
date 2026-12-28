#include "../game/ov002_field.h"
#include "game/ov002_effect_cards.h"

extern int Ov002_CountActiveCards(int id);
extern int Card_GetCardNeededForSummon(int x);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot);
extern int Ov002_CountsAsTwoTributes(int summoner, int id, int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);

/* How many tributes the monsters on the field offer player for summoning cardId. For 0x164a to
 * 0x164f, checkNeededCard counts only monsters that a face-up copy of the needed card, in a
 * Spell/Trap zone of the player, has no link to. */
int Ov002_CountTributesForSummon(int player, int cardId, int checkNeededCard) {
    int controller, slot, i, valid;
    int count = 0;
    char *own, *cursor, *row, *card, *cardRow;
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    own = (char *)&DUEL.players[player & 1];
    for (controller = 0; controller < 2; controller++) {
        row = (char *)&DUEL.players[controller & 1];
        cursor = (char *)((Ov002Player *)row)->slots;
        for (slot = 0; slot < MONSTER_SLOTS;
                slot++, cursor += sizeof(Ov002Slot), row += sizeof(Ov002Slot)) {
            u32 flags;
            if (((Ov002CardWord *)cursor)->id == 0) {
                continue;
            }
            flags = ((Ov002Slot *)(row + 0x30))->flags;
            if (((flags >> 1) | (flags >> 2)) & 1) {
                continue;
            }
            if (!Ov002_CanTributeForSummon(player, controller, slot)) {
                continue;
            }
            valid = 1;
            switch (cardId) {
            case 0x164a:
            case 0x164b:
            case 0x164c:
            case 0x164d:
            case 0x164e:
            case 0x164f:
                if (checkNeededCard) {
                    valid = 0;
                    i = FIRST_BACK_ROW;
                    card = own + 0x30 + FIRST_BACK_ROW * sizeof(Ov002Slot);
                    cardRow = own + FIRST_BACK_ROW * sizeof(Ov002Slot);
                    for (; i < FIELD_SLOT;
                            card += sizeof(Ov002Slot), cardRow += sizeof(Ov002Slot), i++) {
                        if (Card_GetCardNeededForSummon(cardId) == ((Ov002CardWord *)card)->id &&
                                ((Ov002Slot *)(cardRow + 0x30))->faceUp) {
                            if (Ov002_GetSlotLinkKind(controller, slot, player, i) == 0) {
                                valid = 1;
                            }
                        }
                    }
                }
                break;
            case 0x194c:
                if ((controller == player || ((Ov002Slot *)(row + 0x30))->faceUp) &&
                        Ov002_GetSlotAttack(controller, slot) >= 2000) {
                    valid = 1;
                } else {
                    valid = 0;
                }
                break;
            case 0x1a40:
                if ((controller == player || ((Ov002Slot *)(row + 0x30))->faceUp) &&
                        Ov002_SlotHasAttribute(controller, slot, Card_GetAttribute(cardId))) {
                    valid = 1;
                } else {
                    valid = 0;
                }
                break;
            }
            if (valid) {
                count += Ov002_CountsAsTwoTributes(player, cardId, controller, slot) + 1;
            }
        }
    }
    return count;
}
