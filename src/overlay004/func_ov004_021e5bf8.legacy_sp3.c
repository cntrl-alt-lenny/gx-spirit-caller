#include "ov004_setup_keyboard.h"

#define KEY_CELL 0x34
#define CURSOR_CELL 0x40
#define KEY_PITCH 18
#define TEXT_COLOR 2
#define TEXT_FLAGS 0x480

extern const u8 data_ov004_02209014[KEYBOARD_FUNCTION_KEYS];    /* cells of the function keys */
extern const u8 data_ov004_0220900c[KEYBOARD_BUTTONS];          /* cells of the buttons */
extern const UiPoint data_ov004_02209018;                       /* size of a row's canvas */
extern const u16 *data_ov004_0220a660[KEYBOARD_LAYOUTS];  /* characters on the keys */

/* Makes a canvas for text on sprites. */
extern UiCanvas *func_ov004_021ff340(int display, int width, int height, int priority, int *tiles,
                                     int font);
/* Shows a layout with its top at `y`. */
extern void func_ov004_021e4b78(int layout, int hidden, int y);
extern void func_ov004_021e5ab4(UiTask *task, int arg);

/* Makes the keyboard and starts to slide it in. */
void func_ov004_021e5bf8(void) {
    UiArea area = {0, 0, 0, 0};
    int index;
    int row;
    int tiles;
    int column;
    u16 text[2];
    int layout;
    int i;

    area.width = data_ov004_02209020.x;
    area.height = data_ov004_02209020.y;
    data_ov004_02293b1c = func_ov004_021ff97c(sizeof(Keyboard), 4);
    data_ov004_02293b1c->typed = TYPED_NONE;
    data_ov004_02293b1c->selectedKey = 0;
    data_ov004_02293b1c->canDelete = 1;
    data_ov004_02293b1c->canType = 1;
    for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
        data_ov004_02293b1c->keys[i] = func_ov004_021fe7f0(0, KEY_CELL);
        data_ov004_02293b1c->keys[i]->attr01 =
            data_ov004_02293b1c->keys[i]->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        data_ov004_02293b1c->keys[i]->attr2 =
            data_ov004_02293b1c->keys[i]->attr2 & ~UI_OAM_PRIORITY_MASK | 3 << UI_OAM_PRIORITY_SHIFT;
    }
    for (i = 0; i < KEYBOARD_FUNCTION_KEYS; i++) {
        data_ov004_02293b1c->functionKeys[i] = func_ov004_021fe7f0(0, data_ov004_02209014[i]);
        data_ov004_02293b1c->functionKeys[i]->attr01 =
            data_ov004_02293b1c->functionKeys[i]->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        data_ov004_02293b1c->functionKeys[i]->attr2 =
            data_ov004_02293b1c->functionKeys[i]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
    }
    for (i = 0; i < KEYBOARD_BUTTONS; i++) {
        data_ov004_02293b1c->buttons[i] = func_ov004_021fe7a8(0, data_ov004_0220900c[i], 1);
        func_ov004_021fe3b8(data_ov004_02293b1c->buttons[i], -1, UI_OAM_HIDDEN, 0);
        func_ov004_021fe1b0(data_ov004_02293b1c->buttons[i], -1, 3);
    }
    text[1] = 0;
    for (layout = 0; layout < KEYBOARD_LAYOUTS; layout++) {
        for (row = 0; row < KEYBOARD_ROWS; row++) {
            data_ov004_02293b1c->canvases[layout][row] = func_ov004_021ff340(
                0, data_ov004_02209018.x, data_ov004_02209018.y, 0, &tiles, 0);
            index = row * KEYBOARD_COLUMNS;
            area.x = 0;
            for (column = 0; column < KEYBOARD_COLUMNS;
                 column++, index++, area.x += KEY_PITCH) {
                text[0] = data_ov004_0220a660[layout][index];
                func_ov004_021fee8c(data_ov004_02293b1c->canvases[layout][row], area.x, area.y,
                                    area.width, area.height, TEXT_COLOR, TEXT_FLAGS, text);
            }
            if (layout == 0) {
                data_ov004_02293b1c->rows[row] = func_ov004_021fe510(0, tiles, 1);
            }
        }
    }
    data_ov004_02293b1c->cursor = func_ov004_021fe7a8(0, CURSOR_CELL, 1);
    func_ov004_021fe3b8(data_ov004_02293b1c->cursor, -1, UI_OAM_HIDDEN, 0);
    func_ov004_021fe1b0(data_ov004_02293b1c->cursor, -1, 2);
    data_ov004_02293b1c->task = func_ov004_02200b60(0, func_ov004_021e5ab4, 0, 0x78);
    func_ov004_021e4b78(data_ov004_02293b1c->layout, 0, 0xc0);
}
