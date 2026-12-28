#include "../game/ov002_board.h"
#include "../game/ov002_field.h"

extern int Ov002_IsCardVisible(int player, int area, int index);

void Ov002_InitPileView(Ov002PileView *pile, int player, int area) {
    Ov002BoardLocation location;
    int faceUp;

    pile->count = 0;
    faceUp = Ov002_IsCardVisible(player, area, 0);
    location.player = (unsigned short)player;
    location.area = (unsigned short)area;
    location.index = 0;
    location.faceUp = (unsigned short)faceUp;
    location.battlePosition = 0;
    pile->location = location;
    pile->top.active = 0;
}
