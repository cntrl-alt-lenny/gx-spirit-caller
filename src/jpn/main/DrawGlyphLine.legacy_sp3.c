typedef unsigned char u8;
typedef unsigned int u32;
#include "game/tile_surface.h"

extern void LetterChar(struct GlyphTile *a);

void DrawGlyphLine(TileSurface *img, G2dFont *font, int x, int y, int n, Glyph *src) {
    GlyphTile a;
    int xx;
    u32 width, height;
    int xlow, ylow, yy;
    int cw, ch;
    u8 *p;
    int xe, ye;
    int bpt, w, h;
    u8 *buf;
    int xs, ys, skip;

    bpt = (img->bpp << 6) / 8;
    w = (u8)src->widths[1];
    buf = img->pixels;
    width = img->width;
    height = img->height;
    h = font->info->cells->cellHeight;
    if (w == 0) {
        return;
    }
    if (x + w < 0) {
        return;
    }
    if (y + h < 0) {
        return;
    }
    xs = x <= 0 ? 0 : (u32)x >> 3;
    ys = y <= 0 ? 0 : (u32)y >> 3;
    xe = (u32)(x + w + 7) >> 3;
    if (xe >= width) {
        xe = width;
    }
    ye = (u32)(y + h + 7) >> 3;
    if (ye >= height) {
        ye = height;
    }
    cw = xe - xs;
    ch = ye - ys;
    if (cw < 0) {
        return;
    }
    if (ch < 0) {
        return;
    }
    p = buf + bpt * (img->stride * ys + xs);
    skip = (img->stride - cw) * bpt;
    if (x >= 0) {
        x &= 7;
    }
    if (y >= 0) {
        y &= 7;
    }
    xlow = x - cw * 8;
    ylow = y - ch * 8;
    a.src = src->bits;
    a.width = w;
    a.colorBase = n - 1;
    a.height = h;
    a.bits = font->info->cells->bpp;
    a.bpp = img->bpp;
    a.stride = a.bits * font->info->cells->cellWidth;
    for (yy = y; yy > ylow; yy -= 8) {
        a.y = yy;
        for (xx = x; xx > xlow; xx -= 8) {
            a.dst = p;
            a.x = xx;
            LetterChar(&a);
            p += bpt;
        }
        p += skip;
    }
}
