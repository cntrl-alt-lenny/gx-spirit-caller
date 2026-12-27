#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int func_02031538(int x);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *self, Ov002Effect *other);
extern int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern int Ov002_AiShouldUseHandCard(int player);
extern int func_ov002_02296f40(Ov002Effect *effect);

int Ov002_AiTryReplyCard(int side, Ov002AiRule *rule, Ov002Effect *previous) {
    int id = rule->cardId;
    int i, j, player, index;

    if (Card_GetType(id) == CARD_TYPE_TRAP) {
        Ov002LinkLocation *flag;
        char *p = (char *)&EFFECTS;
        int count = EFFECTS.count;
        i = 0;
        if (count > 0) {
            flag = (Ov002LinkLocation *)data_ov002_022ce4aa;
            do {
                if (side == flag->player && id == *(u16 *)(p + 0x300)) {
                    return 0;
                }
                i++;
                flag++;
                p += sizeof(Ov002Effect);
            } while (i < count);
        }
        if (Card_GetIcon(id) == 4 && Ov002_CountInHand(side, URIA_LORD_OF_SEARING_FLAMES)) {
            int k = FIRST_BACK_ROW;
            for (; k < FIELD_SLOT; k++) {
                if (id == Ov002_GetSlotCardId(side, k) && DUEL.players[side &
                        1].slots[k].faceUp == 0) {
                    Ov002Effect card = { 0 };
                    card.id = (u16)id;
                    card.player = (u16)side;
                    card.slot = (u16)k;
                    card.copy = (u16)COPY(SLOT(side, k).card);
                    card.swapPlayer = 0;
                    if (Ov002_CanPlayHandOrSetCard(&card, previous)) {
                        DUEL.selectionPlayer = side;
                        Ov002_RecordSelectedAction(side, k, 0, ACTION_ACTIVATE);
                        return 1;
                    }
                }
            }
        }
    }
    for (j = 0; j < 2; j++) {
        player = side ^ j;
        for (i = 0; i <= FIELD_SLOT; i++) {
            if (id == Ov002_GetSlotCardId(player, i)) {
                if (player == side || (func_02031538(id) && DUEL.players[player &
                        1].slots[i].faceUp)) {
                    Ov002Effect card = { 0 };
                    int valid;
                    card.id = (u16)id;
                    card.player = (u16)player;
                    card.slot = (u16)i;
                    card.copy = (u16)COPY(SLOT(player, i).card);
                    card.swapPlayer = player != side;
                    if (DUEL.players[player & 1].slots[i].faceUp) {
                        valid = Ov002_CanUseFaceUpEffect(&card, previous);
                    } else {
                        valid = Ov002_CanPlayHandOrSetCard(&card, previous);
                    }
                    if (valid && !func_ov002_02296f40(&card) && rule->test(&card, previous)) {
                        DUEL.selectionPlayer = side;
                        Ov002_RecordSelectedAction(player, i, 0, ACTION_ACTIVATE);
                        return 1;
                    }
                }
            }
        }
    }
    index = Ov002_FindInHandById(side, rule->cardId);
    if (index >= 0 && Ov002_AiShouldUseHandCard(side)) {
        Ov002CardWord *row = &DUEL.players[side & 1].hand[index];
        Ov002Effect card = { 0 };
        card.id = id;
        card.player = (u16)side;
        card.slot = HAND;
        card.copy = (u16)(row->player + (row->index << 1));
        if (Ov002_CanPlayHandOrSetCard(&card, previous) && !func_ov002_02296f40(&card) && rule->test(&card,
                previous)) {
            DUEL.selectionPlayer = side;
            Ov002_RecordSelectedAction(side, HAND, index, ACTION_ACTIVATE);
            return 1;
        }
    }
    return 0;
}
