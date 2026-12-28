#include "../game/ov002_board.h"
#include "../game/ov002_field.h"

extern int Ov002_GetPileCount(int player, int area);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_InitBoardCard(Ov002BoardCard *card, int cardId, Ov002BoardLocation *location);

void Ov002_RefreshPileView(Ov002PileView *pile) {
    Ov002BoardLocation location;

    pile->count = Ov002_GetPileCount(pile->location.player, pile->location.area);
    if (pile->count != 0) {
        pile->location.index = (unsigned short)(pile->location.area == DECK ? 0 : pile->count - 1);
        pile->location.faceUp = (unsigned short)Ov002_IsCardVisible(pile->location.player,
                pile->location.area, pile->location.index);
        pile->location.battlePosition = 0;
        Ov002_InitBoardCard(&pile->top, Ov002_GetRawCardIdAt(pile->location.player,
                pile->location.area, pile->location.index), &pile->location);
        if (pile->count <= 1) {
            return;
        }
        location = pile->location;
        location.index = (unsigned short)(location.area == DECK ? 1 : pile->count - 2);
        location.faceUp = (unsigned short)Ov002_IsCardVisible(location.player, location.area,
                location.index);
        location.battlePosition = 0;
        Ov002_InitBoardCard(&pile->second, Ov002_GetRawCardIdAt(location.player, location.area,
                location.index), &location);
    } else {
        pile->location.index = 0;
        pile->top.active = 0;
    }
}
