#include "../game/cell_animation.h"
#include "../game/font_drawing.h"

typedef unsigned short u16;

void NNS_G2dMapScrToCharText(u16 *base, int w, int h, int startX, int startY, int stride,
    int tile, int palette) {
    int xEnd;
    int yEnd;
    int x;
    int y;
    int row;
    int col;
    u16 paletteBits;
    u16 *rowBase;

    if (stride <= 0x20) {
        NNS_G2dMapScrToChar256x16Pltt(base + (stride * startY + startX), w, h, stride, tile,
            palette);
        return;
    }
    yEnd = startY + h;
    xEnd = startX + w;
    paletteBits = palette << 12;
    for (y = startY; y < yEnd; y++) {
        if (y < 0x20) {
            row = y;
        } else {
            row = y + 0x20;
        }
        rowBase = base + row * 32;
        for (x = startX; x < xEnd; x++) {
            if (x < 0x20) {
                col = x;
            } else {
                col = x + 0x3e0;
            }
            rowBase[col] = paletteBits | tile;
            tile++;
        }
    }
}
