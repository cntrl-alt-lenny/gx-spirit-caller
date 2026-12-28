#include "../game/ov002_board_copy.h"
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);

static inline int flagD(Ov002BoardLocation *v) {
    return v->faceUp;
}

static inline int flagE(Ov002BoardLocation *v) {
    return v->battlePosition;
}

void Ov002_SwapBoardCards(Ov002BoardEntries *board, Ov002BoardLocation *src,
        Ov002BoardLocation *dst) {
    Ov002BoardCard *first, *second;
    int temporary[5];

    first = Ov002_FetchBoardCardEntry(board, src->player, src->area, src->index);
    second = Ov002_FetchBoardCardEntry(board, dst->player, dst->area, dst->index);
    CopyBoardCard((Ov002BoardCard *)temporary, first);
    CopyBoardCard(first, second);
    CopyBoardCard(second, (Ov002BoardCard *)temporary);
    {
        Ov002BoardLocation flags = first->location;
        Ov002BoardLocation newFlags = *src;
        newFlags.faceUp = (u16)flagD(&flags);
        newFlags.battlePosition = (u16)flagE(&flags);
        first->location = newFlags;
        first->moveTicks = CARD_MOVE_TICKS;
    }
    {
        Ov002BoardLocation newFlags;
        Ov002BoardLocation flags = second->location;
        newFlags = *dst;
        newFlags.faceUp = (u16)flagD(&flags);
        newFlags.battlePosition = (u16)flagE(&flags);
        second->location = newFlags;
        second->moveTicks = CARD_MOVE_TICKS;
    }
}
