#include "ov004_wifi.h"

extern unsigned short data_ov004_02293bb0;

void func_ov004_021edd68(void) {
    int type;
    int position = 0;

    data_ov004_02293bb4->maxScroll = (data_ov004_02293bb4->visibleCount - 4) * 0x1c;
    if (data_ov004_02293bb4->visibleCount <= 4) {
        type = 0;
        data_ov004_02293bb4->count = 0;
    } else if (data_ov004_02293bb4->visibleCount <= 8) {
        data_ov004_02293bb4->count = 0x1f;
        type = 1;
    } else {
        data_ov004_02293bb4->count = 0x37;
        type = 2;
    }
    if (type != 0) {
        position = func_0208bde0(data_ov004_02293bb0 * data_ov004_02293bb4->count, data_ov004_02293bb4->maxScroll);
    }
    func_ov004_021f7954(type, 0x55, 0xec, 0x3f, position);
}
