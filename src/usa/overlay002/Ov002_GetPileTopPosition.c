#include "game/ov002_position.h"
#include "../game/ov002_duel_info.h"
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

/* The definition takes Ov002PilePoint *out first. Returning the point keeps the stack layout. */
extern Ov002Point Ov002_GetPileBasePosition(int player, int area);

void Ov002_GetPileTopPosition(Ov002Point *out, Ov002PileView *pile) {
    Ov002Point pos = Ov002_GetPileBasePosition(pile->location.player, pile->location.area);
    int height = pile->count / 10;
    int flip;

    if (height > 3) {
        height = 3;
    }
    int extraDeck = pile->location.area == EXTRA_DECK;
    int opposing = pile->location.player == (gOv002_DuelInfo.localPlayer ^ 1);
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
    *out = pos;
}
