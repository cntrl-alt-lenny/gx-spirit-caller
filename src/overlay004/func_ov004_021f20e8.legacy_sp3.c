#include "ov004_setup_address.h"

#define SCROLL_TASK_PRIORITY 0x78

/* Whether the stylus touched something. */
extern BOOL func_ov004_021f2064(void);
/* Chooses an item. */
extern void func_ov004_021f1ee4(int item);
extern void func_ov004_021f1b58(void);

/* Handles the buttons on the settings list. */
void func_ov004_021f20e8(void) {
    if (data_ov004_02293bd4->scrollTask) {
        return;
    }
    if (data_ov004_02293bd4->closing) {
        return;
    }
    if (func_ov004_021f2064()) {
        return;
    }
    if (func_ov004_021ffd70(UI_KEY_A)) {
        func_ov004_021f1ee4(data_ov004_02293bc4);
        return;
    }
    if (func_ov004_021ffd70(UI_KEY_B)) {
        func_ov004_021f8be8(7);
        data_ov004_02293bd4->outcome = 13;
        func_ov004_021e7958(func_ov004_021f1b58);
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_L)) {
        if (data_ov004_02293bd0 == ADDRESS_SCROLL_END) {
            if (data_ov004_02293bd4->refused) {
                return;
            }
            func_ov004_021f8be8(9);
            data_ov004_02293bd4->refused = 1;
            return;
        }
        func_ov004_021f8be8(0x13);
        data_ov004_02293bd4->scrollTask =
            func_ov004_02200b60(0, func_ov004_021f09d8, 0, SCROLL_TASK_PRIORITY);
        return;
    }
    if (func_ov004_021ffd28(UI_KEY_L)) {
        data_ov004_02293bd4->refused = 0;
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_R)) {
        if (data_ov004_02293bd0 == 0) {
            if (data_ov004_02293bd4->refused) {
                return;
            }
            func_ov004_021f8be8(9);
            data_ov004_02293bd4->refused = 1;
            return;
        }
        func_ov004_021f8be8(0x13);
        data_ov004_02293bd4->scrollTask =
            func_ov004_02200b60(0, func_ov004_021f0a84, 0, SCROLL_TASK_PRIORITY);
        return;
    }
    if (func_ov004_021ffd28(UI_KEY_R)) {
        data_ov004_02293bd4->refused = 0;
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_UP)) {
        func_ov004_021f0410(UI_UP);
        return;
    }
    if (func_ov004_021ffd28(UI_KEY_UP)) {
        data_ov004_02293bd4->refused = 0;
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_DOWN)) {
        func_ov004_021f0410(UI_DOWN);
        return;
    }
    if (func_ov004_021ffd28(UI_KEY_DOWN)) {
        data_ov004_02293bd4->refused = 0;
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_LEFT)) {
        func_ov004_021f0410(UI_LEFT);
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_RIGHT)) {
        func_ov004_021f0410(UI_RIGHT);
    }
}
