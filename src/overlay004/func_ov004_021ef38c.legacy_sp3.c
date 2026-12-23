#include "ov004_wifi.h"

void func_ov004_021ef38c(void) {
    int key = func_ov004_021e72b0();
    u8 *digits;
    int offset;

    switch (key) {
    case 0:
        return;
    case 0x10:
        if (data_ov004_02293bbc->position == 0 && data_ov004_02293bbc->digits[2] == 0) {
            break;
        }
        func_ov004_021f8be8(3);
        if (data_ov004_02293bbc->digits[data_ov004_02293bbc->position * 3 + 2] == 0) {
            data_ov004_02293bbc->position--;
        }
        func_020945f4(&data_ov004_02293bbc->digits[data_ov004_02293bbc->position * 3], 0, 3);
        if (data_ov004_02293bbc->position == 0 && data_ov004_02293bbc->digits[2] == 0) {
            func_ov004_021e729c(0);
        }
        func_ov004_021e7288(1);
        func_ov004_021e7274(0);
        break;
    case 0x11:
        if (data_ov004_02293bbc->position < 3U &&
            data_ov004_02293bbc->digits[data_ov004_02293bbc->position * 3 + 2] != 0) {
            func_ov004_021f8be8(1);
            data_ov004_02293bbc->position++;
            func_ov004_021e7274(0);
        }
        break;
    case 0x12:
        data_ov004_02293bbc->outcome = 0;
        func_ov004_021f8be8(7);
        func_ov004_021e7958(func_ov004_021ef2c8);
        return;
    case 0x13:
        if (func_ov004_021eece8() != 0) {
            func_ov004_021f8be8(6);
            data_ov004_02293bbc->outcome = 1;
        } else {
            data_ov004_02293bbc->outcome = 2;
            func_ov004_021f8be8(9);
        }
        data_ov004_02293bbc->position = 3;
        data_ov004_02293bbc->cursor->attr01 = (data_ov004_02293bbc->cursor->attr01 & 0xc1fffcff) | 0x200;
        func_ov004_021eeff4();
        func_ov004_021eee4c();
        func_ov004_021e7958(func_ov004_021ef2c8);
        return;
    default:
        if (data_ov004_02293bbc->position == 3 && func_ov004_021ef2f0(26) != 0) {
            break;
        }
        func_ov004_021f8be8(1);
        digits = data_ov004_02293bbc->digits;
        offset = data_ov004_02293bbc->position * 3;
        if (digits[offset + 2] == 0) {
            digits[offset + 2] = key;
        } else if (digits[offset + 1] == 0) {
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (func_ov004_021ef2f0(26) != 0 && data_ov004_02293bbc->position < 3U) {
                data_ov004_02293bbc->position++;
            }
        } else {
            digits[offset] = digits[offset + 1];
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (data_ov004_02293bbc->position < 3U) {
                data_ov004_02293bbc->position++;
            }
        }
        func_ov004_021e729c(1);
        if (data_ov004_02293bbc->position < 3U) {
            func_ov004_021e7274(1);
        } else {
            func_ov004_021e7274(0);
        }
        if (data_ov004_02293bbc->position == 3 && func_ov004_021ef2f0(26) != 0) {
            func_ov004_021e7288(0);
        }
        break;
    }
    func_ov004_021ef054();
    func_ov004_021eeff4();
}
