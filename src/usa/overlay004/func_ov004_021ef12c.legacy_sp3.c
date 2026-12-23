#include "ov004_wifi.h"

void func_ov004_021ef12c(void) {
    int key = func_ov004_021e709c();
    u8 *digits;
    int offset;

    switch (key) {
    case 0:
        return;
    case 0x10:
        if (data_ov004_0229395c->position == 0 && data_ov004_0229395c->digits[2] == 0) {
            break;
        }
        func_ov004_021f8988(3);
        if (data_ov004_0229395c->digits[data_ov004_0229395c->position * 3 + 2] == 0) {
            data_ov004_0229395c->position--;
        }
        func_02094500(&data_ov004_0229395c->digits[data_ov004_0229395c->position * 3], 0, 3);
        if (data_ov004_0229395c->position == 0 && data_ov004_0229395c->digits[2] == 0) {
            func_ov004_021e7088(0);
        }
        func_ov004_021e7074(1);
        func_ov004_021e7060(0);
        break;
    case 0x11:
        if (data_ov004_0229395c->position < 3U &&
            data_ov004_0229395c->digits[data_ov004_0229395c->position * 3 + 2] != 0) {
            func_ov004_021f8988(1);
            data_ov004_0229395c->position++;
            func_ov004_021e7060(0);
        }
        break;
    case 0x12:
        data_ov004_0229395c->outcome = 0;
        func_ov004_021f8988(7);
        func_ov004_021e7744(func_ov004_021ef068);
        return;
    case 0x13:
        if (func_ov004_021eea88() != 0) {
            func_ov004_021f8988(6);
            data_ov004_0229395c->outcome = 1;
        } else {
            data_ov004_0229395c->outcome = 2;
            func_ov004_021f8988(9);
        }
        data_ov004_0229395c->position = 3;
        data_ov004_0229395c->cursor->attr01 = (data_ov004_0229395c->cursor->attr01 & 0xc1fffcff) | 0x200;
        func_ov004_021eed94();
        func_ov004_021eebec();
        func_ov004_021e7744(func_ov004_021ef068);
        return;
    default:
        if (data_ov004_0229395c->position == 3 && func_ov004_021ef090(26) != 0) {
            break;
        }
        func_ov004_021f8988(1);
        digits = data_ov004_0229395c->digits;
        offset = data_ov004_0229395c->position * 3;
        if (digits[offset + 2] == 0) {
            digits[offset + 2] = key;
        } else if (digits[offset + 1] == 0) {
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (func_ov004_021ef090(26) != 0 && data_ov004_0229395c->position < 3U) {
                data_ov004_0229395c->position++;
            }
        } else {
            digits[offset] = digits[offset + 1];
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (data_ov004_0229395c->position < 3U) {
                data_ov004_0229395c->position++;
            }
        }
        func_ov004_021e7088(1);
        if (data_ov004_0229395c->position < 3U) {
            func_ov004_021e7060(1);
        } else {
            func_ov004_021e7060(0);
        }
        if (data_ov004_0229395c->position == 3 && func_ov004_021ef090(26) != 0) {
            func_ov004_021e7074(0);
        }
        break;
    }
    func_ov004_021eedf4();
    func_ov004_021eed94();
}
