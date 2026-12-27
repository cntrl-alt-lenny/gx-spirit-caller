#include "../game/ov002_markers.h"
#include <nnsys/g2d.h>

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { u32 packed; u16 tag; } LinkSprite;
extern char data_ov002_022d0eb8[];
typedef struct { int x, y; } Point;
extern void Ov002_GetBoardPosition(Point *out, Ov002BoardMarkers *board, int player, int area,
        int index);

static inline void getPoint(Point *result, Ov002BoardMarkers *self, int player, int area,
        int index) {
    Point tmp;

    Ov002_GetBoardPosition(&tmp, self, player, area, index);
    *result = tmp;
}

static inline u32 pack(int x, int y, u32 flags) {
    return flags | (y & 255) | ((u32)x << 23 >> 7);
}

void Ov002_DrawChainLinks(Ov002BoardMarkers *self) {
    Point start;
    LinkSprite animation;
    int i = self->linkCount - 1 - (self->linkTimer > 0);
    int frame;
    u32 flip;
    Ov002BoardLocation *link;

    if (self->linkTimer != 0) {
        if (self->linkTimer > 0) {
            frame = (16 - self->linkTimer) / 4;
            flip = 0;
        } else {
            frame = (-1 - self->linkTimer) / 4;
            flip = 0x10000000;
        }
        link = self->links;
        getPoint(&start, self, link[i + 1].player, link[i + 1].area, link[i + 1].index);
        animation.packed = pack(start.x - 16, start.y - 16, 0x80002000) | flip;
        animation.tag = 0x1400 | ((frame * 1024 + 0xb980) / 128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &animation, 1);
    }
    {
        u32 seen[2] = { 0, 0 };
        Point pos;
        LinkSprite digit;
        for (; i >= 0; i--) {
            link = self->links + i;
            getPoint(&pos, self, link->player, link->area, link->index);
            if (seen[link->player] & (1 << link->area)) {
                continue;
            }
            seen[link->player] |= 1 << link->area;
            digit.packed = pack(pos.x - 8, pos.y - 8, 0x40002000);
            digit.tag = 0x1400 | (((i + 1) % 10 * 256 + 0xa480) / 128);
            if (i + 1 >= 10) {
                digit.packed = pack(pos.x - 5, pos.y - 8, (digit.packed & 0xfe00ff00));
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &digit, 1);
                digit.packed = pack(pos.x - 13, pos.y - 8, (digit.packed & 0xfe00ff00));
                digit.tag = (digit.tag & ~0x3ff) | 0x14b;
            }
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &digit, 1);
            digit.packed = pack(pos.x - 16, pos.y - 16, 0x80002000);
            digit.tag = 0x1541;
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &digit, 1);
        }
    }
}
