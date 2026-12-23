#include "ov004_wifi.h"

extern unsigned short data_ov004_02293950;

void func_ov004_021edb08(void) {
    int type;
    int position = 0;

    data_ov004_02293954->maxScroll = (data_ov004_02293954->visibleCount - 4) * 0x1c;
    if (data_ov004_02293954->visibleCount <= 4) {
        type = 0;
        data_ov004_02293954->count = 0;
    } else if (data_ov004_02293954->visibleCount <= 8) {
        data_ov004_02293954->count = 0x1f;
        type = 1;
    } else {
        data_ov004_02293954->count = 0x37;
        type = 2;
    }
    if (type != 0) {
        position = func_0208bcf8(data_ov004_02293950 * data_ov004_02293954->count, data_ov004_02293954->maxScroll);
    }
    func_ov004_021f76f4(type, 0x55, 0xec, 0x3f, position);
}
