#include "ov004_wifi.h"

extern unsigned char data_ov004_02209884[];

void func_ov004_021f7508(void) {
    UiPoint pos;
    int value;
    int size;

    func_ov004_021ffae8(&pos);
    size = data_ov004_02209884[data_ov004_02293c28->size];
    value = pos.y - data_ov004_02293c28->corner.y - ((unsigned int)size >> 1);
    if (value < 0) {
        value = 0;
    } else if (value >= data_ov004_02293c28->length - size) {
        value = data_ov004_02293c28->length - size;
    }
    func_ov004_021f7314(value);
    data_ov004_02293c28->event = 3;
}
