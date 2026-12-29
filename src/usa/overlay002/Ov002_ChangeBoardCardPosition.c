#include "../game/ov002_board.h"
#include "../game/ov002_markers.h"
#include "../game/scene2d.h"

struct Ov002BoardMarkers;
struct SoundEntry;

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
