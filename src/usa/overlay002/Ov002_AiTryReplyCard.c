#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

enum { ICON_CONTINUOUS = 4 };

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsUsableByEitherPlayer(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_FindInHandById(int player, int cardId);
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern int Ov002_AiShouldUseHandCard(int player);
extern int Ov002_AiShouldSkipActivation(Ov002Effect *effect);

/* Look for the card of one rule on the field, then in the hand, and select it as the reply to the
 * previous effect. With Uria in hand the computer turns up its set Continuous Traps without asking
 * the rule. */
int Ov002_AiTryReplyCard(int side, const Ov002AiRule *rule, Ov002Effect *previous) {
    int id = rule->cardId;
    int i, slot, player, index;

    if (Card_GetType(id) == CARD_TYPE_TRAP) {
        Ov002LinkLocation *location;
        /* cursor moves one effect at a time, so links[0] seen from it is links[i]. Indexing with i
         * changes the registers. */
        char *cursor = (char *)&EFFECTS;
        int count = EFFECTS.count;

        /* A trap that this side already has in the chain is not used again. */
        i = 0;
        if (count > 0) {
            location = gOv002_Chain_LinkLocations;
            do {
                if (side == location->player && id == ((Ov002Chain *)cursor)->links[0].id) {
                    return 0;
                }
                i++;
                location++;
                cursor += sizeof(Ov002Effect);
            } while (i < count);
        }
        if (Card_GetIcon(id) == ICON_CONTINUOUS &&
                Ov002_CountInHand(side, URIA_LORD_OF_SEARING_FLAMES)) {
            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
                if (id == Ov002_GetSlotCardId(side, slot) && SLOT(side, slot).faceUp == 0) {
                    Ov002Effect card = { 0 };

                    card.id = (u16)id;
                    card.player = (u16)side;
                    card.slot = (u16)slot;
                    card.copy = (u16)COPY(SLOT(side, slot).card);
                    card.swapPlayer = 0;
                    if (Ov002_CanPlayHandOrSetCard(&card, previous)) {
                        DUEL.selectionPlayer = side;
                        Ov002_RecordSelectedAction(side, slot, 0, ACTION_ACTIVATE);
                        return 1;
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        player = side ^ i;
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (id == Ov002_GetSlotCardId(player, slot)) {
                if (player == side ||
                        (Card_IsUsableByEitherPlayer(id) && SLOT(player, slot).faceUp)) {
                    Ov002Effect card = { 0 };
                    int valid;

                    card.id = (u16)id;
                    card.player = (u16)player;
                    card.slot = (u16)slot;
                    card.copy = (u16)COPY(SLOT(player, slot).card);
                    card.swapPlayer = player != side;
                    if (SLOT(player, slot).faceUp) {
                        valid = Ov002_CanUseFaceUpEffect(&card, previous);
                    } else {
                        valid = Ov002_CanPlayHandOrSetCard(&card, previous);
                    }
                    if (valid && !Ov002_AiShouldSkipActivation(&card) && rule->test(&card, previous)) {
                        DUEL.selectionPlayer = side;
                        Ov002_RecordSelectedAction(player, slot, 0, ACTION_ACTIVATE);
                        return 1;
                    }
                }
            }
        }
    }
    index = Ov002_FindInHandById(side, rule->cardId);
    if (index >= 0 && Ov002_AiShouldUseHandCard(side)) {
        Ov002CardWord *handCard = &DUEL.players[side & 1].hand[index];
        Ov002Effect card = { 0 };

        card.id = id;
        card.player = (u16)side;
        card.slot = HAND;
        card.copy = (u16)(handCard->player + (handCard->index << 1));
        if (Ov002_CanPlayHandOrSetCard(&card, previous) && !Ov002_AiShouldSkipActivation(&card) &&
                rule->test(&card, previous)) {
            DUEL.selectionPlayer = side;
            Ov002_RecordSelectedAction(side, HAND, index, ACTION_ACTIVATE);
            return 1;
        }
    }
    return 0;
}
