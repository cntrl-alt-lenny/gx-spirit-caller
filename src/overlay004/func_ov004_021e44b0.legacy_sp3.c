#include "ov004_setup_keyboard.h"

/* Neighbours of each key. A negative one depends on the key before. */
extern const s8 data_ov004_022091fc[][4];

/* Draws the cursor on the selected key. */
extern void func_ov004_021e4934(void);

/* Moves the cursor to the key next to it: 0 left, 1 up, 2 right, 3 down. */
void func_ov004_021e44b0(int direction) {
    s8 last = data_ov004_02293b1c->selectedKey;

    data_ov004_02293b1c->selectedKey = data_ov004_022091fc[last][direction];
    if (data_ov004_02293b1c->selectedKey == 0x2e && direction == 3) {
        data_ov004_02293b1c->previousKey = last;
    } else if (data_ov004_02293b1c->selectedKey == KEY_BUTTONS && (direction == 1 || direction == 3)) {
        data_ov004_02293b1c->previousKey = last;
    } else if (data_ov004_02293b1c->selectedKey == KEY_BUTTONS + 1 &&
               (direction == 1 || direction == 3)) {
        if (last != 0x2e) {
            data_ov004_02293b1c->previousKey = last;
        }
    } else if (data_ov004_02293b1c->selectedKey == -1) {
        if (data_ov004_02293b1c->previousKey == 0x23 ||
            data_ov004_02293b1c->previousKey == KEY_DELETE) {
            data_ov004_02293b1c->selectedKey = 0x23;
        } else {
            data_ov004_02293b1c->selectedKey = 0x22;
        }
    } else if (data_ov004_02293b1c->selectedKey == -2) {
        switch (data_ov004_02293b1c->previousKey) {
        case 0:
        case KEY_SPACE:
            data_ov004_02293b1c->selectedKey = KEY_SPACE;
            break;
        case 1:
        case 0x24:
            data_ov004_02293b1c->selectedKey = 0x24;
            break;
        case 3:
        case 0x26:
            data_ov004_02293b1c->selectedKey = 0x26;
            break;
        case 4:
        case 0x27:
            data_ov004_02293b1c->selectedKey = 0x27;
            break;
        case 5:
        case 0x28:
            data_ov004_02293b1c->selectedKey = 0x28;
            break;
        default:
            data_ov004_02293b1c->selectedKey = 0x25;
            break;
        }
    } else if (data_ov004_02293b1c->selectedKey == -3) {
        switch (data_ov004_02293b1c->previousKey) {
        case 6:
        case 0x29:
            data_ov004_02293b1c->selectedKey = 0x29;
            break;
        case 7:
        case 0x2a:
            data_ov004_02293b1c->selectedKey = 0x2a;
            break;
        case 9:
        case 0x2c:
            data_ov004_02293b1c->selectedKey = 0x2c;
            break;
        case 10:
        case 0x2d:
            data_ov004_02293b1c->selectedKey = 0x2d;
            break;
        case 11:
        case 0x22:
        case 0x23:
        case KEY_DELETE:
            data_ov004_02293b1c->selectedKey = 0x2e;
            break;
        default:
            data_ov004_02293b1c->selectedKey = 0x2b;
            break;
        }
    } else if (data_ov004_02293b1c->selectedKey == -4) {
        switch (data_ov004_02293b1c->previousKey) {
        case 0:
        case KEY_SPACE:
            data_ov004_02293b1c->selectedKey = 0;
            break;
        case 1:
        case 0x24:
            data_ov004_02293b1c->selectedKey = 1;
            break;
        case 3:
        case 0x26:
            data_ov004_02293b1c->selectedKey = 3;
            break;
        case 4:
        case 0x27:
            data_ov004_02293b1c->selectedKey = 4;
            break;
        case 5:
        case 0x28:
            data_ov004_02293b1c->selectedKey = 5;
            break;
        default:
            data_ov004_02293b1c->selectedKey = 2;
            break;
        }
    } else if (data_ov004_02293b1c->selectedKey == -5) {
        switch (data_ov004_02293b1c->previousKey) {
        case 6:
        case 0x29:
            data_ov004_02293b1c->selectedKey = 6;
            break;
        case 7:
        case 0x2a:
            data_ov004_02293b1c->selectedKey = 7;
            break;
        case 9:
        case 0x2c:
            data_ov004_02293b1c->selectedKey = 9;
            break;
        case 10:
        case 0x2d:
            data_ov004_02293b1c->selectedKey = 10;
            break;
        case 11:
        case 0x22:
            data_ov004_02293b1c->selectedKey = 11;
            break;
        case 0x23:
        case KEY_DELETE:
            data_ov004_02293b1c->selectedKey = KEY_DELETE;
            break;
        default:
            data_ov004_02293b1c->selectedKey = 8;
            break;
        }
    }
    func_ov004_021e4934();
    func_ov004_021f8be8(8);
}
