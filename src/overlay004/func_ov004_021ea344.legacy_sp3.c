#include "ov004_wifi.h"

extern u8 data_ov004_02293b6c;
extern u8 data_ov004_02293b70;
extern UiOam *data_ov004_02293b78;
extern UiPoint data_ov004_02209444;
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209490[];
extern const UiRectColumn data_ov004_02209492[];
extern const UiRectColumn data_ov004_02209494[];
extern const UiRectColumn data_ov004_02209496[];

static inline void SetPosition(UiOam *s, int x, int y) {
    s->attr01 = (s->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021ea344(void) {
    data_ov004_02293b70 = 0;
    func_ov004_021ea1a8();
    func_ov004_021e3e68(0x10);
    func_ov004_021f8d20(3);
    func_ov004_021e3834(0x39, -1, 0);
    data_ov004_02293b78 = func_ov004_021fe7f0(0, 0x5b);
    SetPosition(data_ov004_02293b78, data_ov004_02209444.x, data_ov004_02209444.y);
    data_ov004_02293b78->priority = 3;
    func_ov004_021e3bf8(data_ov004_02209490[data_ov004_02293b6c][0],
                        data_ov004_02209494[data_ov004_02293b6c][0],
                        data_ov004_02209492[data_ov004_02293b6c][0],
                        data_ov004_02209496[data_ov004_02293b6c][0]);
    func_ov004_021e7958(func_ov004_021ea14c);
}
