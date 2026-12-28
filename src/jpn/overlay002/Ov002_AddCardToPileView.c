#include "../game/ov002_board_copy.h"
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_InitBoardCard(Ov002BoardCard *card, int cardId, Ov002BoardLocation *location);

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
