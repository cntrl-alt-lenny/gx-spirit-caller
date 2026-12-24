#include "../game/ov009_core.h"

/* Which key is under the pen. */
void Ov009_FindTouchedKey(Keypad *keypad) {
    int x, y;

    Touch_GetPoint(&x, &y);
    if (x < 33 || x >= 223 || y < 21 || y >= 157) {
        keypad->besideKeys = 1;
        keypad->timer = 0;
        return;
    }
    keypad->besideKeys = 0;
    {
        int row = 3 - (y - 21) / 34;
        int column = 0;

        if (x < 168) {
            column = (x - 33) / 45 + 1;
        }
        keypad->column = column;
        keypad->row = row;
    }
}
