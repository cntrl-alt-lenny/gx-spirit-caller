#include "ov004_wifi.h"

/* Moves the cursor of the list of connections: 0 left, 1 up, 2 right, 3 down. */
void func_ov004_021f4378(int direction) {
    BOOL moved = TRUE;
    u8 column;
    int below;

    switch (data_ov004_02293990) {
    case 0:
        data_ov004_02293994->column = 0;
        if (direction == 0) {
            data_ov004_02293990 = 2;
        } else if (direction == 2) {
            data_ov004_02293990 = 1;
        } else if (direction == 1) {
            data_ov004_02293990 = SLOT_CURSOR_BOTTOM;
        } else {
            data_ov004_02293990 = SLOT_CURSOR_ERASE;
        }
        break;
    case 1:
        data_ov004_02293994->column = 1;
        if (direction == 0) {
            data_ov004_02293990 = 0;
        } else if (direction == 2) {
            data_ov004_02293990 = 2;
        } else if (direction == 1) {
            data_ov004_02293990 = SLOT_CURSOR_BOTTOM;
        } else {
            data_ov004_02293990 = SLOT_CURSOR_ERASE + 1;
        }
        break;
    case 2:
        data_ov004_02293994->column = 2;
        if (direction == 0) {
            data_ov004_02293990 = 1;
        } else if (direction == 2) {
            data_ov004_02293990 = 0;
        } else if (direction == 1) {
            data_ov004_02293990 = SLOT_CURSOR_BOTTOM;
        } else {
            data_ov004_02293990 = SLOT_CURSOR_ERASE + 2;
        }
        break;
    case SLOT_CURSOR_BOTTOM:
        column = data_ov004_02293994->column;
        below = column + SLOT_CURSOR_ERASE;
        if (direction == 1) {
            data_ov004_02293990 = below;
        } else if (direction == 3) {
            data_ov004_02293990 = column;
        } else {
            moved = FALSE;
        }
        break;
    case SLOT_CURSOR_ERASE:
        data_ov004_02293994->column = 0;
        if (direction == 0) {
            data_ov004_02293990 = SLOT_CURSOR_ERASE + 2;
        } else if (direction == 2) {
            data_ov004_02293990 = SLOT_CURSOR_ERASE + 1;
        } else if (direction == 1) {
            data_ov004_02293990 = 0;
        } else {
            data_ov004_02293990 = SLOT_CURSOR_BOTTOM;
        }
        break;
    case SLOT_CURSOR_ERASE + 1:
        data_ov004_02293994->column = 1;
        if (direction == 0) {
            data_ov004_02293990 = SLOT_CURSOR_ERASE;
        } else if (direction == 2) {
            data_ov004_02293990 = SLOT_CURSOR_ERASE + 2;
        } else if (direction == 1) {
            data_ov004_02293990 = 1;
        } else {
            data_ov004_02293990 = SLOT_CURSOR_BOTTOM;
        }
        break;
    case SLOT_CURSOR_ERASE + 2:
        data_ov004_02293994->column = 2;
        if (direction == 0) {
            data_ov004_02293990 = SLOT_CURSOR_ERASE + 1;
        } else if (direction == 2) {
            data_ov004_02293990 = SLOT_CURSOR_ERASE;
        } else if (direction == 1) {
            data_ov004_02293990 = 2;
        } else {
            data_ov004_02293990 = SLOT_CURSOR_BOTTOM;
        }
        break;
    }
    if (moved) {
        func_ov004_021f8988(8);
        func_ov004_021f4598();
    }
}
