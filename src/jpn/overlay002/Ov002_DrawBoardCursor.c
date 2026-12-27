#include "../game/ov002_markers.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int x,y; } Vec;
typedef struct { u32 attr; u16 tile; u16 pad; } Sprite;
typedef struct { u16 side:1,index:5,offset:8,active:1,pad:1; } Bits;
extern unsigned short data_ov002_022d19bc;
extern struct { int pad,side; } data_ov002_022cd65c;
extern struct { char pad[0x38]; int frame; } gSharedState;
extern short gSinCosTable[];
extern char data_ov002_022d0eb8[];
extern struct { char pad[0xd0]; int mode; } data_ov002_022d0e4c;
extern int func_ov002_022ae5dc(unsigned short *active);
extern void Ov002_GetBoardPosition(Vec *out, void *board, int player, int area, int index);
extern unsigned int Touch_IsHeld(void);
extern int Ov002_CanTouchBoard(int board);
extern int Ov002_IsCursorOnOpponentCard(Ov002BoardMarkers *self);
extern int Ov002_GetBoardCursorAlpha(Ov002BoardMarkers *self);

void Ov002_DrawBoardCursor(Ov002BoardMarkers *self) {
    int colours[6];
    Sprite sprite;
    Vec pos3, pos2, pos;
    Sprite cursor;
    Vec cp;
    Vec s, r, q, p;
    int normalTile, touchTile, i, j, touched, tile, n, alpha;
    char *side;

    if (data_ov002_022d19bc != 0) {
        sprite.attr = 0x80000000;
        sprite.tile = 0x3573;
        if (func_ov002_022ae5dc(&data_ov002_022d19bc) != 0) {
            Ov002_GetBoardPosition(&s, self, data_ov002_022cd65c.side, DECK, 0);
            pos3 = s;
            n = gSharedState.frame;
            sprite.tile &= ~0xc00;
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos3.y - 32 + ((gSinCosTable[((u16)(n <<
                    11) >> 4) * 2] * 4) >> 12)) & 255) | (((pos3.x - 16) & 511) << 16);
            sprite.attr |= 0x2000;
            sprite.attr &= ~0xc00;
            sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
            n = ((n / 16) & 1) * 0x400 + 0xb980;
            sprite.tile = (sprite.tile & ~0x3ff) | (n / 128);
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &sprite, 1);
        } else {
            normalTile = (((u32)self->tick >> 1) & 3) * 0x200;
            touchTile = (self->tick & 3) * 0x200;
            side = (char *)self;
            for (i = 0; i < 2; i++) {
                if (i == self->previous.player && Touch_IsHeld() != 0 &&
                        Ov002_CanTouchBoard(self) != 0) {
                    touched = self->previous.area;
                } else {
                    touched = -1;
                }
                for (j = 0; j < 15; j++) {
                    if ((self->selectable[i] & (1 << j)) && j != HAND) {
                        tile = touched == j ? touchTile : normalTile;
                        Ov002_GetBoardPosition(&r, self, i, j, 0);
                        pos2 = r;
                        sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos2.y - 16) & 255) |
                                (((pos2.x - 16) & 511) << 16);
                        n = tile + 0xb980 + ((j < 10) << 11);
                        sprite.tile = (sprite.tile & ~0x3ff) | (n / 128);
                        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &sprite, 1);
                    }
                }
                if (i == self->previous.player && self->previous.area == HAND &&
                        Touch_IsHeld() != 0 && Ov002_CanTouchBoard(self) != 0) {
                    touched = self->previous.index;
                } else {
                    touched = -1;
                }
                n = *(int *)(side + 0x484);
                if (n >= 8) {
                    n = 8;
                }
                for (j = n - 1; j >= 0; j--) {
                    int offset = j + *(int *)(side + 0x488);
                    if (self->selectable[i] & (1 << (j + HAND_MASK_SHIFT))) {
                        tile = touched == offset ? touchTile : normalTile;
                        Ov002_GetBoardPosition(&q, self, i, HAND, offset);
                        pos = q;
                        sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos.y - 16) & 255) | (((pos.x -
                                16) & 511) << 16);
                        n = tile + 0xb980;
                        sprite.tile = (sprite.tile & ~0x3ff) | (n / 128);
                        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &sprite, 1);
                    }
                }
                side += 0xcc;
            }
        }
    }
    if (!((volatile Ov002Cursor *)&self->cursor)->visible) {
        return;
    }
    if ((self->previewTicks & 4) || self->missedTouch != 0) {
        return;
    }
    Ov002_GetBoardPosition(&p, self, self->cursor.player, self->cursor.area, self->cursor.index);
    cp = p;
    cursor.attr = (((cp.x - 16) & 511) << 16) | (((cp.y - 16) & 255) | 0x80000000);
    cursor.tile = 0x400;
    if (self->cursor.area <= 9) {
        cursor.tile = (cursor.tile & ~0x3ff) | 4;
    }
    NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &cursor, 1);
    if (Ov002_IsCursorOnOpponentCard((Ov002BoardMarkers *)self) != 0) {
        colours[0] = 31;
        colours[1] = 24;
        colours[2] = 28;
        colours[3] = 31;
        colours[4] = 3;
        colours[5] = 18;
    } else {
        colours[0] = 0;
        colours[1] = 31;
        colours[2] = 30;
        colours[3] = 0;
        colours[4] = 14;
        colours[5] = 31;
    }
    alpha = 0;
    if (data_ov002_022d0e4c.mode == 0) {
        alpha = Ov002_GetBoardCursorAlpha(self);
    }
    n = 256 - alpha;
    for (alpha = 0; alpha < 6; alpha++) {
        colours[alpha] = 31 + (((colours[alpha] - 31) * n) >> 8);
    }
    *(u16 *)0x0500061e = colours[0] | (colours[1] << 5) | (colours[2] << 10);
    *(u16 *)0x0500061c = colours[3] | (colours[4] << 5) | (colours[5] << 10);
}
