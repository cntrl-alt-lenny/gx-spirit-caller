#include "ov004_wifi.h"

typedef struct {
    UiPoint pos;
    UiPoint size;
} Area;

extern UiPoint data_ov004_02209570;
extern Area data_ov004_0220957c;
extern u8 data_ov004_02209584[];

void func_ov004_021ef054(void) {
    Area area = data_ov004_0220957c;
    u16 text[2];
    int i;

    area.size = data_ov004_02209570;
    func_ov004_021fee74(data_ov004_02293bbc->canvas, 0);
    text[1] = 0;
    for (i = 0; i < 12; i++) {
        text[0] = data_ov004_02293bbc->digits[i];
        area.pos.x = data_ov004_02209584[i];
        func_ov004_021fee8c(data_ov004_02293bbc->canvas, area.pos.x, area.pos.y, area.size.x, area.size.y, 2, 0x480, text);
    }
    func_ov004_021fedac(data_ov004_02293bbc->canvas);
}
