typedef signed short s16;
typedef unsigned short u16;
typedef long long s64;

struct Src { char pad[0x20]; s16 f20; s16 f22; int f24; int f28; u16 f2c; u16 f2e; };
struct Dst { int f0; int f4; char padc[8]; int f10; int f14; char pad18[0x18]; int f30; int f34; };

extern void func_0208bd50(int a, int b);
extern int func_0208bdf0(void);

void func_02086e3c(struct Dst *d, struct Src *s)
{
    int w = s->f2c << 12;
    int h = s->f2e << 12;
    int u, v;
    func_0208bd50(h, w);
    d->f0 = s->f22;
    d->f14 = s->f22;
    d->f4 = (s->f20 * func_0208bdf0()) >> 12;
    func_0208bd50(w, h);
    u = (int)(((s64)s->f24 * s->f22 + (s64)s->f28 * s->f20) >> 12);
    v = (int)(((s64)s->f24 * s->f20 - (s64)s->f28 * s->f22) >> 12);
    d->f30 = s->f2c * (s->f20 - u) * 16;
    d->f34 = (0 - s->f2e) * ((s->f22 + v) - 0x1000) * 16;
    d->f10 = ((0 - s->f20) * func_0208bdf0()) >> 12;
}
