struct Ov002BoardView;
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern void Ov002_InitBoardCard(Ov002BoardCard *card, int cardId, Ov002BoardLocation *location);
extern void Ov002_AddCardToPileView(Ov002PileView *pile, Ov002BoardCard *src, int onTop);
extern void Ov002_SetBoardCursor(struct Ov002BoardMarkers *board, int player, int area, int index);

void Ov002_AddBoardCard(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src) {
    Ov002PileView *pile;
    Ov002BoardCard *card;
    int area = src->area;
    int player = src->player;

    if (area < EXTRA_DECK) {
        pile = 0;
    } else {
        pile = &board->entries.piles[player][area - EXTRA_DECK];
    }
    card = Ov002_FetchBoardCardEntry(&board->entries, src->player, src->area, src->index);
    if (card) {
        Ov002_InitBoardCard(card, cardId, src);
    }
    if (pile) {
        Ov002_AddCardToPileView(pile, (Ov002BoardCard *)card, 1);
    }
    Ov002_SetBoardCursor(board, src->player, src->area, src->index);
}
