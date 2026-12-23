#include "ov004_wifi.h"

#define SCROLL_TASK_PRIORITY 0x78

/* Handles the buttons on the settings list. */
void func_ov004_021f1e88(void) {
    if (data_ov004_02293974->scrollTask) {
        return;
    }
    if (data_ov004_02293974->dragging) {
        return;
    }
    if (func_ov004_021f1e04()) {
        return;
    }
    if (func_ov004_021ffb10(UI_KEY_A)) {
        func_ov004_021f1c84(data_ov004_02293964);
        return;
    }
    if (func_ov004_021ffb10(UI_KEY_B)) {
        func_ov004_021f8988(7);
        data_ov004_02293974->outcome = 13;
        func_ov004_021e7744(func_ov004_021f18f8);
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_L)) {
        if (data_ov004_02293970 == ADDRESS_SCROLL_END) {
            if (data_ov004_02293974->refused) {
                return;
            }
            func_ov004_021f8988(9);
            data_ov004_02293974->refused = 1;
            return;
        }
        func_ov004_021f8988(0x13);
        data_ov004_02293974->scrollTask =
            func_ov004_02200900(0, func_ov004_021f0778, 0, SCROLL_TASK_PRIORITY);
        return;
    }
    if (func_ov004_021ffac8(UI_KEY_L)) {
        data_ov004_02293974->refused = 0;
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_R)) {
        if (data_ov004_02293970 == 0) {
            if (data_ov004_02293974->refused) {
                return;
            }
            func_ov004_021f8988(9);
            data_ov004_02293974->refused = 1;
            return;
        }
        func_ov004_021f8988(0x13);
        data_ov004_02293974->scrollTask =
            func_ov004_02200900(0, func_ov004_021f0824, 0, SCROLL_TASK_PRIORITY);
        return;
    }
    if (func_ov004_021ffac8(UI_KEY_R)) {
        data_ov004_02293974->refused = 0;
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_UP)) {
        func_ov004_021f01b0(UI_UP);
        return;
    }
    if (func_ov004_021ffac8(UI_KEY_UP)) {
        data_ov004_02293974->refused = 0;
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_DOWN)) {
        func_ov004_021f01b0(UI_DOWN);
        return;
    }
    if (func_ov004_021ffac8(UI_KEY_DOWN)) {
        data_ov004_02293974->refused = 0;
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_LEFT)) {
        func_ov004_021f01b0(UI_LEFT);
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_RIGHT)) {
        func_ov004_021f01b0(UI_RIGHT);
    }
}
