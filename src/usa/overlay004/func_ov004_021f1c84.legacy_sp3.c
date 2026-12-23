#include "ov004_wifi.h"

extern const u8 data_ov004_022093c0[];

void func_ov004_021f1c84(int selection) {
    int row;

    if (!func_ov004_021f1144(selection)) {
        func_ov004_021f8988(9);
        return;
    }

    switch (selection) {
    case 2:
    case 3:
        func_ov004_021f8988(6);
        func_ov004_021f1c0c(((selection - 2) ^ 1) != 0);
        return;
    case 7:
    case 8:
        func_ov004_021f8988(6);
        func_ov004_021f1bd4(((selection - 7) ^ 1) != 0);
        return;
    }

    data_ov004_02293974->outcome = selection;
    if (selection == 11 || selection == 12) {
        func_ov004_021f0174();
        if (!func_ov004_021effb8()) {
            func_ov004_021f8988(9);
            func_ov004_021fa638(6, 1, 1, -1, 0);
            func_ov004_021e7744(func_ov004_021eff6c);
            return;
        }
        if (selection == 11) {
            func_ov004_021f8988(6);
        } else {
            func_ov004_021f8988(14);
        }
    } else if (selection == 13) {
        func_ov004_021f0174();
        func_ov004_021f8988(7);
    } else {
        func_ov004_021f8988(6);
        row = func_ov004_021f0930(data_ov004_022093c0[selection]);
        func_ov004_021f1020(0, 1, row);
        func_ov004_021f0c04();
    }

    func_ov004_021f7650();
    func_ov004_021e7744(func_ov004_021f18f8);
}
