#include "ov004_wifi.h"

extern const u8 data_ov004_02209540[2];

void func_ov004_021eeb2c(void) {
    int mode;
    int option;
    u8 messages[2] = {data_ov004_02209540[0], data_ov004_02209540[1]};

    data_ov004_02293bb8 = func_ov004_021ff97c(sizeof(TextScreen), 4);
    func_ov004_021e78e0(&mode, &option);
    if (mode == 0) {
        func_ov004_021f882c(data_ov004_02293bb8->text);
        data_ov004_02293bb8->length = func_ov004_02200740(data_ov004_02293bb8->text, 0x20);
    }
    func_ov004_021eea54();
    func_ov004_021e3e68(mode + 9);
    if (option == 1) {
        func_ov004_021e3834(0x35, -1, 0);
    } else {
        func_ov004_021e3834(messages[mode], -1, 0);
    }
    func_ov004_021e3ac0(2);
    data_ov004_02293bb8->canvas = func_ov004_021ff18c(0, 0);
    data_ov004_02293bb8->cursor = func_ov004_021fe7f0(0, 0x3e);
    data_ov004_02293bb8->cursor->priority = 3;
    func_ov004_021ee398();
    func_ov004_021ee414();
    func_ov004_021e7958(func_ov004_021ee9f8);
}
