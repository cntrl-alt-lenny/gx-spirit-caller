#include "ov004_wifi.h"

extern unsigned char data_ov004_02209624[];

void func_ov004_021f72a8(void) {
    UiPoint pos;
    int value;
    int size;

    func_ov004_021ff888(&pos);
    size = data_ov004_02209624[data_ov004_022939c8->size];
    value = pos.y - data_ov004_022939c8->corner.y - ((unsigned int)size >> 1);
    if (value < 0) {
        value = 0;
    } else if (value >= data_ov004_022939c8->length - size) {
        value = data_ov004_022939c8->length - size;
    }
    func_ov004_021f70b4(value);
    data_ov004_022939c8->event = 3;
}
