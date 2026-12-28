#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_InitBoardCard(Ov002BoardCard *card, int cardId, Ov002BoardLocation *location);

void Ov002_RemoveCardFromPileView(Ov002PileView *pile) {
    Ov002BoardLocation location;

    pile->count--;
    if (pile->count != 0) {
        pile->location.index = (unsigned short)(pile->location.area == DECK ? 0 : pile->count - 1);
        pile->location.faceUp = (unsigned short)Ov002_IsCardVisible(pile->location.player,
                pile->location.area, pile->location.index);
        pile->location.battlePosition = 0;
        Ov002_InitBoardCard(&pile->top, Ov002_GetRawCardIdAt(pile->location.player,
                pile->location.area, pile->location.index), &pile->location);
        if (pile->count > 1) {
            location = pile->location;
            location.index = (unsigned short)(location.area == DECK ? 1 : pile->count - 2);
            location.faceUp = (unsigned short)Ov002_IsCardVisible(location.player, location.area,
                    location.index);
            location.battlePosition = 0;
            Ov002_InitBoardCard(&pile->second, Ov002_GetRawCardIdAt(location.player, location.area,
                    location.index), &location);
        }
    } else {
        pile->top.active = 0;
    }
}
