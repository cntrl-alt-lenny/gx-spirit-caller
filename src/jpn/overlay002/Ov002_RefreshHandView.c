#include "../game/ov002_board.h"
#include "../game/ov002_field.h"

extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_InitBoardCard(Ov002BoardCard *card, int cardId, Ov002BoardLocation *location);

void Ov002_RefreshHandView(Ov002HandView *hand, int index, int clearRevealed) {
    int i;
    int requested = index;
    Ov002BoardCard *entry;
    Ov002BoardLocation location;
    int handIndex;
    int cardId;
    unsigned short faceUp;

    index = hand->count - HAND_WINDOW;
    if (requested <= index) {
        index = requested;
    }
    if (index <= 0) {
        index = 0;
    }
    if (clearRevealed) {
        int j;
        for (j = 0; j < 4; j++) {
            hand->revealed[j] = 0;
        }
    }
    for (i = 0; i < HAND_WINDOW; i++) {
        entry = &hand->cards[i];
        if (index + i >= hand->count) {
            entry->active = 0;
        } else {
            cardId = DUEL.players[hand->player & 1].hand[index + i].id;
            handIndex = index + i;
            faceUp = Ov002_IsCardVisible(hand->player, HAND, handIndex) ||
                    ((hand->revealed[(unsigned int)handIndex >> 5] >> (handIndex & 31)) & 1);
            location.player = (unsigned short)hand->player;
            location.area = HAND;
            location.index = (unsigned short)handIndex;
            location.faceUp = faceUp;
            location.battlePosition = 0;
            Ov002_InitBoardCard(entry, cardId, &location);
        }
    }
    hand->first = index;
}
