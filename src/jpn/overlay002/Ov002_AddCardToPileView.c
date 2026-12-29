#include "../game/ov002_board_copy.h"
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"
#include "../game/ov002_slot_stats.h"

void Ov002_AddCardToPileView(Ov002PileView *pile, Ov002BoardCard *src, int onTop) {
    Ov002BoardLocation location;

    if (onTop != 0 || pile->count == 0) {
        CopyBoardCard(&pile->top, src);
        pile->count++;
        if (pile->count > 1) {
            location = pile->location;
            location.index = (unsigned short)(location.area == DECK ? 1 : pile->count - 2);
            location.faceUp = (unsigned short)Ov002_IsCardVisible(location.player, location.area,
                    location.index);
            location.battlePosition = 0;
            Ov002_InitBoardCard((Ov002BoardCard *)&pile->second,
                    Ov002_GetRawCardIdAt(location.player, location.area, location.index),
                    &location);
        }
    } else {
        CopyBoardCard(&pile->second, src);
        pile->count++;
    }
}
