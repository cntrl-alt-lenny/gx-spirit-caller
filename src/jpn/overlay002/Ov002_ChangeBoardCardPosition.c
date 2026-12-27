#include "../game/ov002_board.h"

extern Ov002BoardCard *Ov002_FetchBoardCardEntry(void *board, int player, int area, int index);
extern void Ov002_SetBoardCursor(void *board, int player, int area, int index);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_ChangeBoardCardPosition(void *board, Ov002BoardLocation *location) {
    Ov002BoardCard *card = Ov002_FetchBoardCardEntry(board, location->player, location->area,
            location->index);
    if (card != 0) {
        card->location = *location;
        card->moveTicks = CARD_MOVE_TICKS;
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
    Ov002_SetBoardCursor(board, location->player, location->area, location->index);
}
