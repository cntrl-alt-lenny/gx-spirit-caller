#include "../game/ov016_core.h"

/* The key at the chosen place: a digit, or one of KEYPAD_LEFT to KEYPAD_ERASE_ALL. */
int Ov016_GetChosenKey(CodeInput *input) {
    switch (input->row) {
    case 0:
        return input->column + 1;
    case 1:
        if (input->column < 3) {
            return input->column + 4;
        }
        return KEYPAD_ERASE_ALL;
    case 2:
        if (input->column < 3) {
            return input->column + 7;
        }
        return KEYPAD_OK;
    case 3:
        switch (input->column) {
        case 0:
            return 0;
        case 1:
            return KEYPAD_LEFT;
        case 2:
            return KEYPAD_RIGHT;
        }
    }
}
