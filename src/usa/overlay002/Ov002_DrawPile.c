#include "../game/ov002_field.h"
#include "../game/ov002_view.h"
#include <nnsys/g2d.h>

typedef struct { int x, y; } Point;
typedef struct { unsigned int attr; unsigned short tile; unsigned short pad; } Sprite;

extern void Ov002_GetPileBasePosition(Point *out, int player, int area);
extern void Ov002_DrawBoardCard(void *card);
extern int Ov002_GetCardAnimationDelay(void *card);
extern unsigned char data_ov002_022d0eb8[];
extern int data_ov002_022cd65c[];

void Ov002_DrawPile(Ov002PileView *pile) {
    Point p;
    Sprite digit, icon;
    Point temp;
    int x, value, y, count;

    if (pile->count == 0) {
        return;
    }
    Ov002_GetPileBasePosition(&temp, pile->location.player, pile->location.area);
    p = temp;
    value = pile->count;
    x = p.x + 5;
    if (value != 0) {
        y = (p.y + 6) & 0xff;
        do {
            int tile = (((value % 10) << 7) + 0x3600) / 128;
            digit.attr = y | ((x & 0x1ff) << 16);
            digit.tile = tile | 0x5400;
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &digit, 1);
            value /= 10;
            x -= 4;
        } while (value != 0);
    }
    Ov002_DrawBoardCard(pile);
    if (Ov002_GetCardAnimationDelay(pile) != 0 || Ov002_GetCardAnimationDelay(&pile->second) != 0) {
        if (pile->count > 1) {
            Ov002_DrawBoardCard(&pile->second);
        }
    }
    count = pile->count / 10;
    if (count > 3) {
        count = 3;
    }
    if (count != 0) {
        x = (pile->location.area == EXTRA_DECK) ^
                (pile->location.player == (data_ov002_022cd65c[1] ^ 1));
        count = count - 1 + 3 * x;
        y = p.y - 16;
        x = p.x - 16;
        icon.attr = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80000000);
        icon.tile = ((count << 9) + 0x800) / 128 | 0x2800;
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &icon, 1);
    }
}
