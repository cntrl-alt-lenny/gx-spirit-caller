#include "game/ov002_position.h"
#include "../game/ov002_oam.h"
#include "../game/scene2d.h"
#include "../game/ov002_markers.h"

#define ATTR01_FLIP_X 0x10000000
#define SHAPE_MASK 0xfe00ff00               /* everything but the position */
#define TILE_MASK 0x3ff
/* These sprites count their pictures in steps of 128 bytes. */
#define PICTURE(offset) ((offset) / 128)
#define LINK_ATTR2 (ATTR2_PRIORITY(1) | ATTR2_PALETTE(1))

enum { DIGIT_PICTURES = 0xa480, LINK_PICTURES = 0xb980, LINK_BACK = 0x141 };
enum { DIGIT_BYTES = 256, LINK_FRAME_BYTES = 1024 };

extern void Ov002_GetBoardPosition(Ov002Point *out, Ov002BoardEntries *board, int player, int area, int index);

static inline void getPoint(Ov002Point *result, Ov002BoardMarkers *self, int player, int area,
        int index) {
    Ov002Point point;

    Ov002_GetBoardPosition(&point, &self->entries, player, area, index);
    *result = point;
}

static inline u32 placeSprite(int x, int y, u32 shape) {
    return shape | (y & 255) | ((u32)x << 23 >> 7);
}

/* Draw a number over each card in the chain, once per place. While linkTimer runs, the link just
 * added or taken away has an animation instead; a leaving link plays it mirrored. */
void Ov002_DrawChainLinks(Ov002BoardMarkers *self) {
    Ov002Point start;
    Sprite animation;
    int i = self->linkCount - 1 - (self->linkTimer > 0);
    int frame;
    u32 flip;
    Ov002BoardLocation *link;

    if (self->linkTimer != 0) {
        if (self->linkTimer > 0) {
            frame = (LINK_TICKS - self->linkTimer) / 4;
            flip = 0;
        } else {
            frame = (-1 - self->linkTimer) / 4;
            flip = ATTR01_FLIP_X;
        }
        link = self->links;
        getPoint(&start, self, link[i + 1].player, link[i + 1].area, link[i + 1].index);
        animation.attr01 = placeSprite(start.x - 16, start.y - 16,
                ATTR01_32X32 | ATTR01_256_COLOURS) | flip;
        animation.attr2 = LINK_ATTR2 | PICTURE(frame * LINK_FRAME_BYTES + LINK_PICTURES);
        NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &animation, 1);
    }
    {
        u32 drawnAreas[2] = { 0, 0 };
        Ov002Point position;
        Sprite sprite;

        for (; i >= 0; i--) {
            link = self->links + i;
            getPoint(&position, self, link->player, link->area, link->index);
            if (drawnAreas[link->player] & (1 << link->area)) {
                continue;
            }
            drawnAreas[link->player] |= 1 << link->area;
            sprite.attr01 = placeSprite(position.x - 8, position.y - 8,
                    ATTR01_16X16 | ATTR01_256_COLOURS);
            sprite.attr2 = LINK_ATTR2 | PICTURE((i + 1) % 10 * DIGIT_BYTES + DIGIT_PICTURES);
            if (i + 1 >= 10) {
                sprite.attr01 = placeSprite(position.x - 5, position.y - 8,
                        sprite.attr01 & SHAPE_MASK);
                NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1);
                sprite.attr01 = placeSprite(position.x - 13, position.y - 8,
                        sprite.attr01 & SHAPE_MASK);
                sprite.attr2 = (sprite.attr2 & ~TILE_MASK) | PICTURE(DIGIT_BYTES + DIGIT_PICTURES);
            }
            NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1);
            sprite.attr01 = placeSprite(position.x - 16, position.y - 16,
                    ATTR01_32X32 | ATTR01_256_COLOURS);
            sprite.attr2 = LINK_ATTR2 | LINK_BACK;
            NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1);
        }
    }
}
