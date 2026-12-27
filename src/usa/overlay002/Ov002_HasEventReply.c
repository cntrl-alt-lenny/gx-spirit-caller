#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern char data_ov002_022cf098[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov002Effect *other);
extern int Ov002_CanActivateHandAgainstEffect(int player, int index, Ov002Effect *other);
extern int Ov002_MatchesEventReplyFilter(int side, int card);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_HasEventReply(int player, int applyFilter) {
    int side, slot, id;
    Ov002CardWord *card;
    Ov002Player *row;
    unsigned handIndex;

    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            id = Ov002_GetSlotCardId(side, slot);
            if (id && Ov002_CanActivateSlotAgainstEffect(player, side, slot, 0)) {
                if (!applyFilter || Ov002_MatchesEventReplyFilter(player, id)) {
                    return 1;
                }
            }
        }
    }
    handIndex = 0;
    if (handIndex < *(unsigned *)(data_ov002_022cf098 + (player & 1) * sizeof(Ov002Player))) {
        row = &DUEL.players[player & 1];
        card = row->hand;
        do {
            id = card->id;
            if (Ov002_CanActivateHandAgainstEffect(player, handIndex, 0)) {
                if (!applyFilter || Ov002_MatchesEventReplyFilter(player, id)) {
                    return 1;
                }
            }
            handIndex++;
            card++;
        } while (handIndex < row->handCount);
    }
    return Ov002_CountListableCards(player, 0xfffe, GRAVE) != 0;
}
