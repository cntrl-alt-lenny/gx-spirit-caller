#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern void Ov002_MoveBoardCard(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src,
        Ov002BoardLocation *dst);
extern void Ov002_FinishCardMove(Ov002BoardCard *card);

void Ov002_MoveBoardCardImmediately(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src,
        Ov002BoardLocation *dst) {
    Ov002BoardCard *card = Ov002_FetchBoardCardEntry(&board->entries, src->player, src->area, src->index);

    if (card != 0 && card->active != 0) {
        Ov002_MoveBoardCard(board, cardId, src, dst);
        card = Ov002_FetchBoardCardEntry(&board->entries, dst->player, dst->area, dst->index);
        if (card != 0) {
            Ov002_FinishCardMove((Ov002BoardCard *)card);
        }
    }
}
