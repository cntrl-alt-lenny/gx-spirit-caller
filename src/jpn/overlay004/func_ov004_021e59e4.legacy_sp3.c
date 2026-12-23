#include "ov004_wifi.h"

#define KEY_CELL 0x34
#define CURSOR_CELL 0x40
#define KEY_PITCH 18
#define TEXT_COLOR 2
#define TEXT_FLAGS 0x480

extern const u8 data_ov004_02208db4[KEYBOARD_FUNCTION_KEYS];    /* cells of the function keys */
extern const u8 data_ov004_02208dac[KEYBOARD_BUTTONS];          /* cells of the buttons */
extern const UiPoint data_ov004_02208db8;                       /* size of a row's canvas */
extern const u16 *data_ov004_0220a400[KEYBOARD_LAYOUTS];  /* characters on the keys */

/* Makes the keyboard and starts to slide it in. */
void func_ov004_021e59e4(void) {
    UiArea area = {0, 0, 0, 0};
    int index;
    int row;
    int tiles;
    int column;
    u16 text[2];
    int layout;
    int i;

    area.width = data_ov004_02208dc0.x;
    area.height = data_ov004_02208dc0.y;
    data_ov004_022938bc = func_ov004_021ff71c(sizeof(Keyboard), 4);
    data_ov004_022938bc->typed = TYPED_NONE;
    data_ov004_022938bc->selectedKey = 0;
    data_ov004_022938bc->canDelete = 1;
    data_ov004_022938bc->canType = 1;
    for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
        data_ov004_022938bc->keys[i] = func_ov004_021fe590(0, KEY_CELL);
        data_ov004_022938bc->keys[i]->attr01 =
            data_ov004_022938bc->keys[i]->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        data_ov004_022938bc->keys[i]->attr2 =
            data_ov004_022938bc->keys[i]->attr2 & ~UI_OAM_PRIORITY_MASK | 3 << UI_OAM_PRIORITY_SHIFT;
    }
    for (i = 0; i < KEYBOARD_FUNCTION_KEYS; i++) {
        data_ov004_022938bc->functionKeys[i] = func_ov004_021fe590(0, data_ov004_02208db4[i]);
        data_ov004_022938bc->functionKeys[i]->attr01 =
            data_ov004_022938bc->functionKeys[i]->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        data_ov004_022938bc->functionKeys[i]->attr2 =
            data_ov004_022938bc->functionKeys[i]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
    }
    for (i = 0; i < KEYBOARD_BUTTONS; i++) {
        data_ov004_022938bc->buttons[i] = func_ov004_021fe548(0, data_ov004_02208dac[i], 1);
        func_ov004_021fe158(data_ov004_022938bc->buttons[i], -1, UI_OAM_HIDDEN, 0);
        func_ov004_021fdf50(data_ov004_022938bc->buttons[i], -1, 3);
    }
    text[1] = 0;
    for (layout = 0; layout < KEYBOARD_LAYOUTS; layout++) {
        for (row = 0; row < KEYBOARD_ROWS; row++) {
            data_ov004_022938bc->canvases[layout][row] = func_ov004_021ff0e0(
                0, data_ov004_02208db8.x, data_ov004_02208db8.y, 0, &tiles, 0);
            index = row * KEYBOARD_COLUMNS;
            area.x = 0;
            for (column = 0; column < KEYBOARD_COLUMNS;
                 column++, index++, area.x += KEY_PITCH) {
                text[0] = data_ov004_0220a400[layout][index];
                func_ov004_021fec2c(data_ov004_022938bc->canvases[layout][row], area.x, area.y,
                                    area.width, area.height, TEXT_COLOR, TEXT_FLAGS, text);
            }
            if (layout == 0) {
                data_ov004_022938bc->rows[row] = func_ov004_021fe2b0(0, tiles, 1);
            }
        }
    }
    data_ov004_022938bc->cursor = func_ov004_021fe548(0, CURSOR_CELL, 1);
    func_ov004_021fe158(data_ov004_022938bc->cursor, -1, UI_OAM_HIDDEN, 0);
    func_ov004_021fdf50(data_ov004_022938bc->cursor, -1, 2);
    data_ov004_022938bc->task = func_ov004_02200900(0, func_ov004_021e58a0, 0, 0x78);
    func_ov004_021e4964(data_ov004_022938bc->layout, 0, 0xc0);
}
