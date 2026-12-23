#include "../game/ov009_core.h"

/* The code of the chosen key: the digit, or a KEY_CODE_. */
int Ov009_GetKeyCode(Keypad *keypad) {
    if (keypad->besideKeys != 0) {
        return KEY_CODE_NONE;
    }
    {
        int row = keypad->row;

        switch (row) {
        case 3: {
            int column = keypad->column;

            if (column > 0) {
                return column + (3 - row) * 3;
            }
            return KEY_CODE_EMPTY;
        }
        case 2: {
            int column = keypad->column;

            if (column > 0) {
                return column + (3 - row) * 3;
            }
            return KEY_CODE_ERASE_ALL;
        }
        case 1: {
            int column = keypad->column;

            if (column == 0) {
                return KEY_CODE_OK;
            }
            return column + (3 - row) * 3;
        }
        case 0: {
            int column = keypad->column;

            switch (column) {
            case 0:
                return KEY_CODE_OK;
            case 1:
                return 0;
            case 2:
                return KEY_CODE_LEFT;
            case 3:
                return KEY_CODE_RIGHT;
            }
            goto noKey;
        }
        }
    }

noKey:
    keypad->besideKeys = 1;
    return KEY_CODE_NONE;
}
