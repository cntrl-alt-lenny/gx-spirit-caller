#include "ov004_wifi.h"

typedef struct {
    UiPoint pos;
    UiPoint size;
} Area;

extern UiPoint data_ov004_02209310;
extern Area data_ov004_0220931c;
extern u8 data_ov004_02209324[];

void func_ov004_021eedf4(void) {
    Area area = data_ov004_0220931c;
    u16 text[2];
    int i;

    area.size = data_ov004_02209310;
    func_ov004_021fec14(data_ov004_0229395c->canvas, 0);
    text[1] = 0;
    for (i = 0; i < 12; i++) {
        text[0] = data_ov004_0229395c->digits[i];
        area.pos.x = data_ov004_02209324[i];
        func_ov004_021fec2c(data_ov004_0229395c->canvas, area.pos.x, area.pos.y, area.size.x, area.size.y, 2, 0x480, text);
    }
    func_ov004_021feb4c(data_ov004_0229395c->canvas);
}
