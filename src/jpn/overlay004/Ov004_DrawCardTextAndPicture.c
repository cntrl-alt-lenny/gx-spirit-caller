#include "ov004_card.h"

/* Commands of the geometry engine, counted from the first one that is used here. */
#define GE_MTX_MODE (*(volatile u32 *)0x04000440)
#define GE_COMMANDS ((volatile u32 *)0x04000444)
enum {
    GE_PUSH_MATRIX = 0, GE_POP_MATRIX = 1, GE_LOAD_IDENTITY = 4, GE_SCALE = 10, GE_TRANSLATE = 11,
    GE_TEXTURE_COORD = 17, GE_VERTEX_16 = 18, GE_POLYGON_ATTR = 24, GE_TEXTURE = 25,
    GE_TEXTURE_PALETTE = 26, GE_DIFFUSE_AMBIENT = 31, GE_SPECULAR_EMISSION = 32, GE_BEGIN = 47,
    GE_END = 48
};
enum { MATRIX_POSITION_VECTOR = 2, MATRIX_TEXTURE };
#define QUADS 1
#define PAIR(low, high) ((u32)(u16)(high) << 16 | (u16)(low))
#define TEXEL(n) ((n) * 16)
#define TEXTURE_128X128_COMPRESSED 0x56400000

/* Draws the card text first. If CardText_Draw reports success, draws the picture at the
 * requested width. FX(1) gives the full 128-pixel width. */
void Ov004_DrawCardTextAndPicture(int width) {
    volatile u32 *ge = GE_COMMANDS;

    if (!CardText_Draw()) {
        return;
    }
    G3d_ResetDrawingState();
    G3i_OrthoW_(0, FX(192), 0, FX(256), -FX(1024), FX(1024), FX(1024), 1, 0);
    ge[GE_PUSH_MATRIX] = 0;
    ge[GE_TRANSLATE] = FX(51);
    ge[GE_TRANSLATE] = FX(96);
    ge[GE_TRANSLATE] = FX(1);
    ge[GE_SCALE] = width << 7;
    ge[GE_SCALE] = FX(128);
    ge[GE_SCALE] = FX(1);
    GE_MTX_MODE = MATRIX_TEXTURE;
    ge[GE_LOAD_IDENTITY] = 0;
    GE_MTX_MODE = MATRIX_POSITION_VECTOR;
    ge[GE_DIFFUSE_AMBIENT] = 0x4210ffff;
    ge[GE_SPECULAR_EMISSION] = 0x4210;
    ge[GE_TEXTURE] = TEXTURE_128X128_COMPRESSED | CARD_TEXTURE / 8;
    ge[GE_TEXTURE_PALETTE] = CARD_PALETTE / 16;
    ge[GE_POLYGON_ATTR] = 0x1f00c0;
    ge[GE_BEGIN] = QUADS;
    ge[GE_TEXTURE_COORD] = PAIR(0, 0);
    ge[GE_VERTEX_16] = PAIR(-FX(1) / 2, -FX(1) / 2);
    ge[GE_VERTEX_16] = 0;
    ge[GE_TEXTURE_COORD] = PAIR(TEXEL(128), 0);
    ge[GE_VERTEX_16] = PAIR(FX(1) / 2, -FX(1) / 2);
    ge[GE_VERTEX_16] = 0;
    ge[GE_TEXTURE_COORD] = PAIR(TEXEL(128), TEXEL(128));
    ge[GE_VERTEX_16] = PAIR(FX(1) / 2, FX(1) / 2);
    ge[GE_VERTEX_16] = 0;
    ge[GE_TEXTURE_COORD] = PAIR(0, TEXEL(128));
    ge[GE_VERTEX_16] = PAIR(-FX(1) / 2, FX(1) / 2);
    ge[GE_VERTEX_16] = 0;
    ge[GE_END] = 0;
    ge[GE_POP_MATRIX] = 1;
}
