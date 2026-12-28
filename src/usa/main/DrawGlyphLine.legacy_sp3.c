typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Info {
    u8 b0;
    u8 h;
    u8 pad[4];
    u8 b6;
} Info;

typedef struct Outer {
    int pad0;
    int pad4;
    Info *info;
} Outer;

typedef struct Wid {
    u8 b0;
    u8 w;
} Wid;

typedef struct Src {
    Wid *wid;
    int q;
} Src;

typedef struct Img {
    u8 *buf;
    u32 w;
    u32 h;
    u8 depth;
    u8 pad[3];
    u32 stride;
} Img;

typedef struct GlyphTile {
    u8 *ptr;
    int q;
    int x;
    int y;
    int w;
    int h;
    int area;
    int b6;
    int depth;
    u32 colorBase;
} Args;

extern void LetterChar(struct GlyphTile *a);

void DrawGlyphLine(Img *img, Outer **out, int x, int y, int n, Src *src) {
    Args a;
    int xx;
    u32 width, height;
    int xlow, ylow, yy;
    int cw, ch;
    u8 *p;
    int xe, ye;
    int bpt, w, h;
    u8 *buf;
    int xs, ys, skip;

    bpt = (img->depth << 6) / 8;
    w = src->wid->w;
    buf = img->buf;
    width = img->w;
    height = img->h;
    h = (*out)->info->h;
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
    a.q = src->q;
    a.w = w;
    a.colorBase = n - 1;
    a.h = h;
    a.b6 = (*out)->info->b6;
    a.depth = img->depth;
    a.area = a.b6 * (*out)->info->b0;
    for (yy = y; yy > ylow; yy -= 8) {
        a.y = yy;
        for (xx = x; xx > xlow; xx -= 8) {
            a.ptr = p;
            a.x = xx;
            LetterChar(&a);
            p += bpt;
        }
        p += skip;
    }
}
