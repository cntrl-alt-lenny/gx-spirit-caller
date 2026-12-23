#include <nitro/fx_div.h>

typedef long long s64;
typedef struct {
    int pad[6];
    int x, y;
    short s, c;
    int tx, ty;
    unsigned short w, h;
} Transform;
void func_02086f24(int *out, Transform *p)
{
    int w = p->w << 12;
    int h = p->h << 12;
    int xs, yc;
    int x, y, sn, c;
    s64 a, b;
    int t, tx, ty, width;
    FX_DivAsync(h, w);
    c = p->c;
    x = p->x;
    sn = p->s;
    y = p->y;
    out[0] = (s64)x * c >> 12;
    xs = (s64)x * sn >> 12;
    yc = (s64)y * c >> 12;
    out[5] = yc;
    out[1] = ((int)((s64)y * sn >> 12) * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    b = ((s64)p->tx * p->c + (s64)p->ty * p->s) >> 12;
    a = ((s64)p->tx * p->s - (s64)p->ty * p->c) >> 12;
    t = yc + (int)((a * p->y) >> 12) - 0x1000;
    out[12] = (p->w * (xs - (int)((b * p->x) >> 12))) << 4;
    out[13] = (-p->h * t) << 4;
    out[4] = (-xs * FX_GetDivResult()) >> 12;
}







