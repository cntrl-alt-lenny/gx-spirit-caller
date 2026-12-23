#include "ov004_wifi.h"

extern const u8 data_ov004_022092e0[2];

void func_ov004_021ee8cc(void) {
    int mode;
    int option;
    u8 messages[2] = {data_ov004_022092e0[0], data_ov004_022092e0[1]};

    data_ov004_02293958 = func_ov004_021ff71c(sizeof(TextScreen), 4);
    func_ov004_021e76cc(&mode, &option);
    if (mode == 0) {
        func_ov004_021f85cc(data_ov004_02293958->text);
        data_ov004_02293958->length = func_ov004_022004e0(data_ov004_02293958->text, 0x20);
    }
    func_ov004_021ee7f4();
    func_ov004_021e3c54(mode + 9);
    if (option == 1) {
        func_ov004_021e3620(0x35, -1, 0);
    } else {
        func_ov004_021e3620(messages[mode], -1, 0);
    }
    func_ov004_021e38ac(2);
    data_ov004_02293958->canvas = func_ov004_021fef2c(0, 0);
    data_ov004_02293958->cursor = func_ov004_021fe590(0, 0x3e);
    data_ov004_02293958->cursor->priority = 3;
    func_ov004_021ee138();
    func_ov004_021ee1b4();
    func_ov004_021e7744(func_ov004_021ee798);
}
