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
    u32 layout;
} Img;

typedef struct Args {
    u8 *ptr;
    int q;
    int x;
    int y;
    int w;
    int h;
    int area;
    int b6;
    int depth;
    int last;
} Args;

extern int GetCharIndex1D(int x, int y, int w, int h, int sx, int sy);
extern void LetterChar(Args *a);

void DrawGlyph1D(Img *img, Outer **out, int x, int y, int n, Src *src) {
    Args a;
    u32 layout;
    int ylow, height, width;
    int w;
    int cw, ch, xe, ye;
    int yy, xx, xlow;
    int tx;
    u32 iw, ih;
    u8 *buf;
    int xs, ys;
    int h;
    int bpt;
    int sy, sx;

    bpt = (img->depth << 6) / 8;
    w = src->wid->w;
    iw = img->w;
    ih = img->h;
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
    if (xe >= iw) {
        xe = iw;
    }
    ye = (u32)(y + h + 7) >> 3;
    if (ye >= ih) {
        ye = ih;
    }
    cw = xe - xs;
    ch = ye - ys;
    if (cw < 0) {
        return;
    }
    if (ch < 0) {
        return;
    }
    buf = img->buf;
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
    a.last = n - 1;
    a.h = h;
    a.b6 = (*out)->info->b6;
    a.depth = img->depth;
    a.area = a.b6 * (*out)->info->b0;
    layout = img->layout;
    width = img->w;
    height = img->h;
    sx = ((u8 *)&layout)[0];
    sy = ((u8 *)&layout)[1];
    for (yy = y; yy > ylow; yy -= 8, ys++) {
        a.y = yy;
        tx = xs;
        for (xx = x; xx > xlow; tx++, xx -= 8) {
            int index = GetCharIndex1D(tx, ys, width, height, sx, sy);

            a.x = xx;
            a.ptr = buf + index * bpt;
            LetterChar(&a);
        }
    }
}
