#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

typedef struct { int x, y; } Vec;

extern Vec Ov002_GetPileBasePosition(int out, int player);
extern int data_ov002_022cd65c[];

Vec Ov002_GetPileTopPosition(Ov002PileView *pile, int unused1) {
    Vec pos = Ov002_GetPileBasePosition(pile->location.player, pile->location.area);
    int height = pile->count / 10;
    int flip;

    if (height > 3) {
        height = 3;
    }
    int extraDeck = pile->location.area == EXTRA_DECK;
    int opposing = pile->location.player == (data_ov002_022cd65c[1] ^ 1);
    flip = extraDeck ^ opposing;
    switch (height) {
    case 1:
        pos.y -= 1;
        break;
    case 2:
        pos.x += flip ? -1 : 1;
        pos.y -= 2;
        break;
    case 3:
        pos.x += flip ? -1 : 1;
        pos.y -= 3;
        break;
    }
    return pos;
}
