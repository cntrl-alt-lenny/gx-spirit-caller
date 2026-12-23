/* func_ov004_021f1920: handle the scroll bar of the manual connection settings
 * screen. Dragging the bar moves the list to the matching position, letting go
 * snaps it to a whole line, and the arrow buttons start a task that scrolls by
 * one line, with an error sound at either end of the list. */

#include "ov004_wifi.h"

typedef UiCanvas UiCanvas;

void func_ov004_021f1920(void) {
    int offset;

    if (data_ov004_02293974->scrollTask != 0) {
        return;
    }
    if (data_ov004_02293974->dragDelay != 0) {
        data_ov004_02293974->dragDelay--;
    }

    switch (func_ov004_021f768c()) {
    case 0:
        break;
    case 1:
        data_ov004_02293974->dragging = 1;
        break;
    case 2:
        if (data_ov004_02293974->dragDelay != 0) {
            break;
        }
        func_ov004_021e39a4();
        data_ov004_02293970 = func_ov004_021f76a0() * 145 / 55;
        func_ov004_021f14c8();
        data_ov004_02293974->dragDelay = 4;
        break;
    case 3:
        data_ov004_02293974->dragging = 0;
        data_ov004_02293970 = func_ov004_021f76a0() * 145 / 55;
        func_ov004_021f8988(0x13);
        func_ov004_021f14c8();
        offset = func_0208bca0(data_ov004_02293970, 29);
        if (offset == 0) {
            func_ov004_021f0530();
        } else if (offset < 16) {
            data_ov004_02293974->scrollTask = func_ov004_02200900(0, func_ov004_021f0824, 0, 0x78);
        } else {
            data_ov004_02293974->scrollTask = func_ov004_02200900(0, func_ov004_021f0778, 0, 0x78);
        }
        break;
    case 4:
        if (data_ov004_02293970 == 0) {
            if (data_ov004_02293974->atEnd == 0) {
                func_ov004_021f8988(9);
                data_ov004_02293974->atEnd = 1;
            }
        } else {
            func_ov004_021f8988(0x13);
            data_ov004_02293974->scrollTask = func_ov004_02200900(0, func_ov004_021f0824, 0, 0x78);
        }
        break;
    case 6:
        if (data_ov004_02293970 == 145) {
            if (data_ov004_02293974->atEnd == 0) {
                func_ov004_021f8988(9);
                data_ov004_02293974->atEnd = 1;
            }
        } else {
            func_ov004_021f8988(0x13);
            data_ov004_02293974->scrollTask = func_ov004_02200900(0, func_ov004_021f0778, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        data_ov004_02293974->atEnd = 0;
        break;
    }
}
