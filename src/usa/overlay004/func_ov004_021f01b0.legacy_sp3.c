#include "ov004_wifi.h"

#define SCROLL_TASK_PRIORITY 0x78

/* Moves the cursor of the settings list. */
void func_ov004_021f01b0(int direction) {
    WifiProfile *profile = func_ov004_021f88a0();
    int moved = 0;
    u8 item = data_ov004_02293964;

    if (item == ADDRESS_ITEM_AUTO_DNS + 1 && !profile->autoAddress) {
        if (direction == UI_LEFT) {
            return;
        }
        if (direction == UI_RIGHT) {
            return;
        }
    }
    switch (item) {
    case 0:
        if (direction == UI_UP) {
            data_ov004_02293964 = ADDRESS_ITEM_TOP_BUTTON;
        } else if (direction == UI_DOWN) {
            data_ov004_0229396c++;
        } else {
            moved = 2;
        }
        break;
    case ADDRESS_ITEM_LAST:
        if (direction == UI_UP) {
            data_ov004_0229396c--;
        } else if (direction == UI_DOWN) {
            data_ov004_02293964 = data_ov004_02293974->lastButton;
        } else {
            moved = 2;
        }
        break;
    case ADDRESS_ITEM_TOP_BUTTON:
        if (direction == UI_UP) {
            if (data_ov004_02293974->refused) {
                return;
            }
            func_ov004_021f8988(9);
            data_ov004_02293974->refused = 1;
            return;
        }
        if (direction == UI_DOWN) {
            data_ov004_02293964 = 0;
            data_ov004_0229396c = 0;
            data_ov004_02293970 = 0;
            func_ov004_021f14c8();
            func_ov004_021f7680(0);
        } else {
            moved = 2;
        }
        break;
    case ADDRESS_ITEM_LEFT_BUTTON:
    case ADDRESS_ITEM_RIGHT_BUTTON:
        data_ov004_02293974->lastButton = item;
        if (direction == UI_UP) {
            data_ov004_02293964 = ADDRESS_ITEM_LAST;
            data_ov004_0229396c = ADDRESS_ROWS - 1;
            data_ov004_02293970 = ADDRESS_SCROLL_END;
            func_ov004_021f14c8();
            func_ov004_021f7680(0x37);
        } else if (direction == UI_DOWN) {
            if (data_ov004_02293974->refused) {
                return;
            }
            func_ov004_021f8988(9);
            data_ov004_02293974->refused = 1;
            return;
        } else if (item == ADDRESS_ITEM_LEFT_BUTTON) {
            data_ov004_02293964 = ADDRESS_ITEM_RIGHT_BUTTON;
        } else {
            data_ov004_02293964 = ADDRESS_ITEM_LEFT_BUTTON;
        }
        break;
    default:
        if (direction == UI_UP) {
            if (data_ov004_0229396c != 0) {
                data_ov004_0229396c--;
            } else {
                func_ov004_021f8988(0x13);
                data_ov004_02293974->scrollTask =
                    func_ov004_02200900(0, func_ov004_021f0824, 0, SCROLL_TASK_PRIORITY);
                return;
            }
        } else if (direction == UI_DOWN) {
            if (data_ov004_0229396c < ADDRESS_ROWS - 1) {
                data_ov004_0229396c++;
            } else {
                func_ov004_021f8988(0x13);
                data_ov004_02293974->scrollTask =
                    func_ov004_02200900(0, func_ov004_021f0778, 0, SCROLL_TASK_PRIORITY);
                return;
            }
        } else {
            moved = 2;
            if (item == ADDRESS_ITEM_AUTO_ADDRESS) {
                data_ov004_02293964 = ADDRESS_ITEM_AUTO_ADDRESS + 1;
            } else if (item == ADDRESS_ITEM_AUTO_ADDRESS + 1) {
                data_ov004_02293964 = ADDRESS_ITEM_AUTO_ADDRESS;
            } else if (item == ADDRESS_ITEM_AUTO_DNS) {
                data_ov004_02293964 = ADDRESS_ITEM_AUTO_DNS + 1;
            } else if (item == ADDRESS_ITEM_AUTO_DNS + 1) {
                data_ov004_02293964 = ADDRESS_ITEM_AUTO_DNS;
            } else {
                break;
            }
            func_ov004_021f8988(8);
            func_ov004_021f05fc();
        }
        break;
    }
    if (moved == 2) {
        return;
    }
    func_ov004_021f8988(8);
    if (moved == 0) {
        func_ov004_021f0530();
    }
}
