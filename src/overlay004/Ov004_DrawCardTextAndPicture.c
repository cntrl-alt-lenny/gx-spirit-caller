#include "ov004_card.h"

enum { MATRIX_POSITION_VECTOR = 2, MATRIX_TEXTURE };
#define QUADS 1
#define PAIR(low, high) ((u32)(u16)(high) << 16 | (u16)(low))
#define TEXEL(n) ((n) * 16)
#define TEXTURE_128X128_COMPRESSED 0x56400000

/* Draws the card text first. If CardText_Draw reports success, draws the picture at the
 * requested width. FX(1) gives the full 128-pixel width. */
void Ov004_DrawCardTextAndPicture(int width) {
    if (!CardText_Draw()) {
        return;
    }
    G3d_ResetDrawingState();
    G3i_OrthoW_(0, FX(192), 0, FX(256), -FX(1024), FX(1024), FX(1024), 1, 0);
    REG_MTX_PUSH = 0;
    REG_MTX_TRANS = FX(51);
    REG_MTX_TRANS = FX(96);
    REG_MTX_TRANS = FX(1);
    REG_MTX_SCALE = width << 7;
    REG_MTX_SCALE = FX(128);
    REG_MTX_SCALE = FX(1);
    REG_MTX_MODE = MATRIX_TEXTURE;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = MATRIX_POSITION_VECTOR;
    REG_DIF_AMB = 0x4210ffff;
    REG_SPE_EMI = 0x4210;
    REG_TEXIMAGE_PARAM = TEXTURE_128X128_COMPRESSED | CARD_TEXTURE / 8;
    REG_PLTT_BASE = CARD_PALETTE / 16;
    REG_POLYGON_ATTR = 0x1f00c0;
    REG_BEGIN_VTXS = QUADS;
    REG_TEXCOORD = PAIR(0, 0);
    REG_VTX_16 = PAIR(-FX(1) / 2, -FX(1) / 2);
    REG_VTX_16 = 0;
    REG_TEXCOORD = PAIR(TEXEL(128), 0);
    REG_VTX_16 = PAIR(FX(1) / 2, -FX(1) / 2);
    REG_VTX_16 = 0;
    REG_TEXCOORD = PAIR(TEXEL(128), TEXEL(128));
    REG_VTX_16 = PAIR(FX(1) / 2, FX(1) / 2);
    REG_VTX_16 = 0;
    REG_TEXCOORD = PAIR(0, TEXEL(128));
    REG_VTX_16 = PAIR(-FX(1) / 2, FX(1) / 2);
    REG_VTX_16 = 0;
    REG_END_VTXS = 0;
    REG_MTX_POP = 1;
}
