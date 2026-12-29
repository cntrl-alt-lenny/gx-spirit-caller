#include "../game/ov002_oam.h"
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"
#include "../game/ov002_turn.h"
#include <nnsys/g2d.h>

#include "../game/ov002_duel_tables.h"

typedef Ov002PilePoint Point;
typedef struct { unsigned int attr; unsigned short tile; unsigned short pad; } Sprite;

extern void Ov002_GetPileBasePosition(Ov002PilePoint *out, int player, int area);
extern void Ov002_DrawBoardCard(Ov002BoardCard *card);
extern int Ov002_GetCardAnimationDelay(Ov002BoardCard *card);

/* Draws a pile: its number of cards, its top card, the second while either is delayed, and from
   ten cards on an icon for its height, one step for each ten up to three. */
void Ov002_DrawPile(Ov002PileView *pile) {
    Point position;
    Sprite digit, icon;
    Point result;
    int x, rest, y, height;

    if (pile->count == 0) {
        return;
    }
    Ov002_GetPileBasePosition(&result, pile->location.player, pile->location.area);
    position = result;
    rest = pile->count;
    x = position.x + 5;
    if (rest != 0) {
        y = (position.y + 6) & 0xff;
        do {
            int tile = (((rest % 10) << 7) + 0x3600) / 128;
            digit.attr = y | ((x & 0x1ff) << 16);
            digit.tile = tile | 0x5400;
            NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &digit, 1);
            rest /= 10;
            x -= 4;
        } while (rest != 0);
    }
    Ov002_DrawBoardCard(&pile->top);
    if (Ov002_GetCardAnimationDelay(&pile->top) != 0 ||
            Ov002_GetCardAnimationDelay(&pile->second) != 0) {
        if (pile->count > 1) {
            Ov002_DrawBoardCard(&pile->second);
        }
    }
    height = pile->count / 10;
    if (height > 3) {
        height = 3;
    }
    if (height != 0) {
        /* x first says which of the two sets of pictures to use */
        x = (pile->location.area == EXTRA_DECK) ^
                (pile->location.player == (DUEL_INFO.localPlayer ^ 1));
        height = height - 1 + 3 * x;
        y = position.y - 16;
        x = position.x - 16;
        icon.attr = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80000000);
        icon.tile = ((height << 9) + 0x800) / 128 | 0x2800;
        NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &icon, 1);
    }
}
