#include "../game/ov002_buttons.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int x,y; } Point;
typedef struct {
    u32 attr; union { u16 tile;
    struct { u16 name:10, priority:2, palette:4; } style; }; u16 pad;
} Oam;
extern int gSave[];
#define BOARD_LAYOUT ((int)((u32)(gSave[1]<<27)>>30))
extern char data_ov002_022d1330[], data_ov002_022d0eb8[];
extern struct { char pad[0x90]; Ov002BoardLocation bits; } data_ov002_022d1830;
extern char gSharedState[];
extern unsigned int Touch_IsHeld(void);
extern int CardText_HasMore(void);
extern void func_0208b008(int matrix, int a, int b);
extern void Ov002_GetBoardPosition(Point *out, char *board, int player, int area, int index);
extern int Ov002_CanCancelFieldSelection(int allowForKindsTwoAndThree);
extern int Ov002_AcquireActionButtonTiles(Ov002ButtonPanel *menu, int action);
extern void Ov002_DrawActionLabel(Ov002ButtonPanel *self);

static inline void pos(Oam *o, int x, int y) {
    o->attr = (o->attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
}

static inline void tile(Oam *o, int t) {
    o->tile = (o->tile & ~0x3ff) | t;
}

void Ov002_DrawActionMenu(Ov002ButtonPanel *menu) {
    int i;
    int field;
    int xoff, yoff;
    Ov002BoardLocation bits;
    Oam o;
    Point p, out;
    int m[4];

    for (i = 0; i < 3; i++) {
        menu->ages[i]++;
    }
    field = BOARD_LAYOUT;
    xoff = field % 2 ? 231 : 0;
    if (menu->active) {
        bits = data_ov002_022d1830.bits;
        Ov002_GetBoardPosition(&out, data_ov002_022d1330, bits.player, bits.area, bits.index);
        p = out;
        o.attr = 0x40000000;
        o.tile = 0x6000;
        if (data_ov002_022d0e4c.inputState != 1) {
            int j;
            for (j = 0; j < menu->count; j++) {
                pos(&o, p.x - menu->count * 12 / 2 + j * 12, p.y - 26);
                tile(&o, (((menu->actions[j] << 7) + 0x3b00)) / 128);
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
            }
        } else {
            int scale, affine, width, y, adjust;
            scale = 0x9000 / (9 - menu->opening);
            func_0208b008((int)m, scale, scale);
            affine = NNS_G2dEntryOamManagerAffine(data_ov002_022d0eb8, m);
            width = 0x19000 / scale;
            adjust = -(33 - width) / 2;
            y = p.y - 14 - width - (32 - width) / 2;
            if (menu->changed == 1) {
                Ov002_DrawActionLabel((Ov002ButtonPanel *)menu);
            }
            o.attr = (o.attr & 0x3fff3fff) | 0x80000000;
            if ((!Touch_IsHeld() || menu->pressed != 0) && menu->current >= 0 &&
                    menu->opening == 0) {
                int x = p.x - menu->count * 25 / 2 + menu->current * 25 + adjust;
                int frame;
                o.attr = (o.attr & 0xfe00ff00) | (y & 255) | ((u32)x << 23 >> 7);
                if (*(int *)(gSharedState + 0x38) & 16) {
                    frame = 0;
                } else {
                    frame = 1;
                }
                o.tile = (o.tile & ~0x3ff) | ((0x5880 + (frame << 9)) / 128);
                o.attr &= ~0xc00;
                o.style.palette = 1;
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
                if (y - 12 >= 0 && menu->changed == 0) {
                    int x = p.x - menu->count * 25 / 2 + menu->current * 25 + 12;
                    if (x - menu->labelWidth / 2 < 0) {
                        x = menu->labelWidth / 2;
                    }
                    if (x + menu->labelWidth / 2 >= 256) {
                        x = 256 - menu->labelWidth / 2;
                    }
                    o.attr = (o.attr & 0x3fff3fff) | 0x80004000;
                    o.attr &= ~0x2000;
                    o.attr &= ~0xc00;
                    o.style.palette = 7;
                    for (i = 0; i < 3; i++) {
                        pos(&o, x - menu->labelWidth / 2 + i * 32, y - 12);
                        tile(&o, (0x5c80 + (i << 8)) / 128);
                        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
                    }
                }
            }
            o.attr = (o.attr & 0x3fff3fff) | 0x80000000;
            o.attr |= 0x2000;
            o.attr &= ~0xc00;
            o.style.palette = 2;
            o.attr = (o.attr & 0xc1fffcff) | 0x100 | (affine << 25);
            for (i = 0; i < menu->count; i++) {
                int blink = 0;
                if (menu->current == i && (menu->pressed || menu->timer)) {
                    blink = 1 - (menu->timer / 2) % 2;
                }
                pos(&o, p.x - width * menu->count / 2 + i * width + adjust, y);
                tile(&o, ((Ov002_AcquireActionButtonTiles(menu, menu->actions[i]) + (blink <<
                        10))) / 128);
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
            }
            o.attr &= 0xc1fffcff;
            if (menu->opening) {
                menu->opening--;
            }
            if (menu->changed) {
                menu->changed--;
            }
        }
        {
            int selected;
            o.attr = (o.attr & 0x3fff3fff) | 0x80000000;
            o.attr |= 0x2000;
            o.attr &= ~0xc00;
            o.style.palette = 2;
            o.style.priority = 1;
            yoff = 171 - ((BOARD_LAYOUT / 2) << 4);
            pos(&o, xoff, yoff);
            selected = menu->hover == 0 && menu->pressed != 0;
            selected |= data_ov002_022d0e4c.cardText;
            tile(&o, (selected * 1024 + 0x5f80) / 128);
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
            if (Ov002_CanCancelFieldSelection(0)) {
                pos(&o, xoff, yoff - 21);
                tile(&o, (((menu->hover == 4 && menu->pressed != 0) * 1024 + 0x7f80)) / 128);
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
            }
            if (!CardText_HasMore()) {
                return;
            }
            pos(&o, 231, 16 - ((BOARD_LAYOUT / 2) << 4));
            tile(&o, (((menu->hover == 1 && menu->pressed != 0) * 1024 + 0x6780)) / 128);
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
        }
    } else {
        yoff = 171 - ((field / 2) << 4);
        o.attr = 0x80002000;
        o.tile = 0x2400;
        pos(&o, xoff, yoff);
        tile(&o, (((menu->hover == 2) * 1024 + 0x6f80)) / 128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
        pos(&o, xoff, yoff - 21);
        tile(&o, (((menu->hover == 3) * 1024 + 0x7780)) / 128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &o, 1);
    }
}
