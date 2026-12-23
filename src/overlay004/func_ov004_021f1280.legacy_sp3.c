#include "ov004_wifi.h"

extern const UiArea data_ov004_022095f0;
extern const UiArea data_ov004_022095f8;
extern const UiArea data_ov004_02209600;
extern const u8 data_ov004_0220963c[][3];

static inline void SetPosition(UiOam *oam, int x, int y)
{
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetPriority(UiOam *oam, int prio)
{
    oam->attr2 = (oam->attr2 & ~0xc00) | (prio << 10);
}

void func_ov004_021f1280(int a, int b, int c)
{
    u16 xs[5] = { data_ov004_022095f0.x, data_ov004_02209600.x, data_ov004_02209600.x,
                   data_ov004_022095f8.x, data_ov004_022095f8.x };
    UiOam **p = &data_ov004_02293bd4->frames[c];

    if (a == 1 || a == 2) {
        if (func_ov004_021f0b6c(c) == 2) {
            p = &data_ov004_02293bd4->frames[5];
        } else {
            p = &data_ov004_02293bd4->frames[6];
        }
    }
    if (data_ov004_0220963c[a][b]) {
        func_ov004_021fe828(0, data_ov004_0220963c[a][b], *p);
        SetPosition(*p, xs[a], 0);
        SetPriority(*p, 3);
    } else {
        SetPosition(*p, 0x100, 0);
    }
}
