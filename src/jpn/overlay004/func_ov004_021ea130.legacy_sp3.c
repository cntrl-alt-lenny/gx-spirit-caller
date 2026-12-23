#include "ov004_wifi.h"

extern u8 data_ov004_0229390c;
extern u8 data_ov004_02293910;
extern UiOam *data_ov004_02293918;
extern UiPoint data_ov004_022091e4;
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209230[];
extern const UiRectColumn data_ov004_02209232[];
extern const UiRectColumn data_ov004_02209234[];
extern const UiRectColumn data_ov004_02209236[];

static inline void SetPosition(UiOam *s, int x, int y) {
    s->attr01 = (s->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021ea130(void) {
    data_ov004_02293910 = 0;
    func_ov004_021e9f94();
    func_ov004_021e3c54(0x10);
    func_ov004_021f8ac0(3);
    func_ov004_021e3620(0x39, -1, 0);
    data_ov004_02293918 = func_ov004_021fe590(0, 0x5b);
    SetPosition(data_ov004_02293918, data_ov004_022091e4.x, data_ov004_022091e4.y);
    data_ov004_02293918->priority = 3;
    func_ov004_021e39e4(data_ov004_02209230[data_ov004_0229390c][0],
                        data_ov004_02209234[data_ov004_0229390c][0],
                        data_ov004_02209232[data_ov004_0229390c][0],
                        data_ov004_02209236[data_ov004_0229390c][0]);
    func_ov004_021e7744(func_ov004_021e9f38);
}
