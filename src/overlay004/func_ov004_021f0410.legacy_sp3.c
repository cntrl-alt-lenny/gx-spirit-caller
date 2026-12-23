#include "ov004_setup_address.h"
#include "ov004_setup_profile.h"

#define SCROLL_TASK_PRIORITY 0x78

/* Redraws the list, moves the scroll bar, places the cursor. */
extern void func_ov004_021f1728(void);
extern void func_ov004_021f78e0(int position);
extern void func_ov004_021f0790(void);
extern void func_ov004_021f085c(void);

/* Moves the cursor of the settings list. */
void func_ov004_021f0410(int direction) {
    WifiProfile *profile = func_ov004_021f8b00();
    int moved = 0;
    u8 item = data_ov004_02293bc4;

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
            data_ov004_02293bc4 = ADDRESS_ITEM_TOP_BUTTON;
        } else if (direction == UI_DOWN) {
            data_ov004_02293bcc++;
        } else {
            moved = 2;
        }
        break;
    case ADDRESS_ITEM_LAST:
        if (direction == UI_UP) {
            data_ov004_02293bcc--;
        } else if (direction == UI_DOWN) {
            data_ov004_02293bc4 = data_ov004_02293bd4->lastButton;
        } else {
            moved = 2;
        }
        break;
    case ADDRESS_ITEM_TOP_BUTTON:
        if (direction == UI_UP) {
            if (data_ov004_02293bd4->refused) {
                return;
            }
            func_ov004_021f8be8(9);
            data_ov004_02293bd4->refused = 1;
            return;
        }
        if (direction == UI_DOWN) {
            data_ov004_02293bc4 = 0;
            data_ov004_02293bcc = 0;
            data_ov004_02293bd0 = 0;
            func_ov004_021f1728();
            func_ov004_021f78e0(0);
        } else {
            moved = 2;
        }
        break;
    case ADDRESS_ITEM_LEFT_BUTTON:
    case ADDRESS_ITEM_RIGHT_BUTTON:
        data_ov004_02293bd4->lastButton = item;
        if (direction == UI_UP) {
            data_ov004_02293bc4 = ADDRESS_ITEM_LAST;
            data_ov004_02293bcc = ADDRESS_ROWS - 1;
            data_ov004_02293bd0 = ADDRESS_SCROLL_END;
            func_ov004_021f1728();
            func_ov004_021f78e0(0x37);
        } else if (direction == UI_DOWN) {
            if (data_ov004_02293bd4->refused) {
                return;
            }
            func_ov004_021f8be8(9);
            data_ov004_02293bd4->refused = 1;
            return;
        } else if (item == ADDRESS_ITEM_LEFT_BUTTON) {
            data_ov004_02293bc4 = ADDRESS_ITEM_RIGHT_BUTTON;
        } else {
            data_ov004_02293bc4 = ADDRESS_ITEM_LEFT_BUTTON;
        }
        break;
    default:
        if (direction == UI_UP) {
            if (data_ov004_02293bcc != 0) {
                data_ov004_02293bcc--;
            } else {
                func_ov004_021f8be8(0x13);
                data_ov004_02293bd4->scrollTask =
                    func_ov004_02200b60(0, func_ov004_021f0a84, 0, SCROLL_TASK_PRIORITY);
                return;
            }
        } else if (direction == UI_DOWN) {
            if (data_ov004_02293bcc < ADDRESS_ROWS - 1) {
                data_ov004_02293bcc++;
            } else {
                func_ov004_021f8be8(0x13);
                data_ov004_02293bd4->scrollTask =
                    func_ov004_02200b60(0, func_ov004_021f09d8, 0, SCROLL_TASK_PRIORITY);
                return;
            }
        } else {
            moved = 2;
            if (item == ADDRESS_ITEM_AUTO_ADDRESS) {
                data_ov004_02293bc4 = ADDRESS_ITEM_AUTO_ADDRESS + 1;
            } else if (item == ADDRESS_ITEM_AUTO_ADDRESS + 1) {
                data_ov004_02293bc4 = ADDRESS_ITEM_AUTO_ADDRESS;
            } else if (item == ADDRESS_ITEM_AUTO_DNS) {
                data_ov004_02293bc4 = ADDRESS_ITEM_AUTO_DNS + 1;
            } else if (item == ADDRESS_ITEM_AUTO_DNS + 1) {
                data_ov004_02293bc4 = ADDRESS_ITEM_AUTO_DNS;
            } else {
                break;
            }
            func_ov004_021f8be8(8);
            func_ov004_021f085c();
        }
        break;
    }
    if (moved == 2) {
        return;
    }
    func_ov004_021f8be8(8);
    if (moved == 0) {
        func_ov004_021f0790();
    }
}
