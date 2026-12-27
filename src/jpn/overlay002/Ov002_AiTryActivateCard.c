#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int func_02031538(int);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_FindInHandById(int player, int);
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *self, Ov002Effect *other);
extern int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern int Ov002_AiShouldUseHandCard(int player);
extern int func_ov002_02296f40(Ov002Effect *effect);

int Ov002_AiTryActivateCard(int player, const Ov002AiRule *rule) {
    int id = rule->cardId;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        int i = 0;
        int side = player ^ pass;
        char *row = (char *)&DUEL + (side & 1) * sizeof(Ov002Player);
        Ov002CardWord *entry = (Ov002CardWord *)(row + 0x30);
        for (; i <= FIELD_SLOT; row += sizeof(Ov002Slot), entry = (Ov002CardWord *)((char *)entry +
                sizeof(Ov002Slot)), i++) {
            if (id != Ov002_GetSlotCardId(side, i)) {
                continue;
            }
            if ((*(unsigned int *)(row + 0x40) >> 6) & 1) {
                continue;
            }
            if (((*(unsigned int *)(row + 0x40) >> 1) | (*(unsigned int *)(row + 0x40) >> 2)) & 1) {
                continue;
            }
            if (side != player) {
                if (!func_02031538(id) || !*(u16 *)(row + 0x38)) {
                    continue;
                }
            }
            {
                Ov002Effect card = { 0 };
                int ok;
                card.id = (u16)id;
                card.player = (u16)side;
                card.slot = (u16)i;
                card.copy = (u16)(COPY_AT(entry));
                card.swapPlayer = (u16)(side != player);
                if (*(u16 *)(row + 0x38) != 0) {
                    ok = Ov002_CanUseFaceUpEffect(&card, 0);
                } else {
                    ok = Ov002_CanPlayHandOrSetCard(&card, 0);
                }
                if (!ok) {
                    continue;
                }
                if (func_ov002_02296f40(&card)) {
                    continue;
                }
                if (!rule->test(&card, 0)) {
                    continue;
                }
                TURN.selectionPlayer = player;
                Ov002_RecordSelectedAction(side, i, 0, ACTION_ACTIVATE);
                TURN.actionRunning = 1;
                return 1;
            }
        }
    }
    {
        int index = Ov002_FindInHandById(player, rule->cardId);
        if (index >= 0 && Ov002_AiShouldUseHandCard(player)) {
            Ov002Effect card = { 0 };
            {
                Ov002CardWord *entry = (Ov002CardWord *)((char *)&DUEL + (player & 1) *
                        sizeof(Ov002Player) + 0x120);
                card.id = entry[index].id;
                card.player = (u16)player;
                card.slot = HAND;
                card.swapPlayer = 0;
                card.copy = (u16)(COPY(entry[index]));
            }
            if (Ov002_CanPlayHandOrSetCard(&card, 0) && !func_ov002_02296f40(&card) && rule->test(&card,
                    0)) {
                TURN.selectionPlayer = player;
                Ov002_RecordSelectedAction(player, HAND, index, ACTION_ACTIVATE);
                TURN.actionRunning = 1;
                return 1;
            }
        }
    }
    return 0;
}
