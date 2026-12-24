#include "ov004_wifi.h"

#define KEY_CELL 0x34
#define CURSOR_CELL 0x40
#define KEY_PITCH 18

extern const u8 gOv004_FunctionKeyCells[KEYBOARD_FUNCTION_KEYS];    /* cells of the function keys */
extern const u8 gOv004_KeyboardButtonCells[KEYBOARD_BUTTONS];          /* cells of the buttons */
extern const UiPoint gOv004_KeyRowSize;                       /* size of a row's canvas */
extern const u16 *gOv004_KeyboardCharacters[KEYBOARD_LAYOUTS];  /* characters on the keys */

/* Makes the keyboard and starts to slide it in. */
void Ov004_OpenKeyboard(void) {
    UiArea area = {0, 0, 0, 0};
    int index;
    int row;
    int tiles;
    int column;
    u16 text[2];
    int layout;
    int i;

    area.width = gOv004_KeySize.x;
    area.height = gOv004_KeySize.y;
    gOv004_Keyboard = Ov004_AllocCleared(sizeof(Keyboard), 4);
    gOv004_Keyboard->typed = TYPED_NONE;
    gOv004_Keyboard->selectedKey = 0;
    gOv004_Keyboard->canDelete = 1;
    gOv004_Keyboard->canType = 1;
    for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
        gOv004_Keyboard->keys[i] = Ov004_CreateCellEntry(UI_BOTTOM, KEY_CELL);
        gOv004_Keyboard->keys[i]->attr01 =
            gOv004_Keyboard->keys[i]->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        gOv004_Keyboard->keys[i]->attr2 =
            gOv004_Keyboard->keys[i]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
    }
    for (i = 0; i < KEYBOARD_FUNCTION_KEYS; i++) {
        gOv004_Keyboard->functionKeys[i] =
            Ov004_CreateCellEntry(UI_BOTTOM, gOv004_FunctionKeyCells[i]);
        gOv004_Keyboard->functionKeys[i]->attr01 =
            gOv004_Keyboard->functionKeys[i]->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        gOv004_Keyboard->functionKeys[i]->attr2 =
            gOv004_Keyboard->functionKeys[i]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
    }
    for (i = 0; i < KEYBOARD_BUTTONS; i++) {
        gOv004_Keyboard->buttons[i] =
            Ov004_CreateCellSprite(UI_BOTTOM, gOv004_KeyboardButtonCells[i], 1);
        Ov004_SetSpriteEffect(gOv004_Keyboard->buttons[i], UI_WHOLE_SPRITE, UI_OAM_HIDDEN, 0);
        Ov004_SetSpritePriority(gOv004_Keyboard->buttons[i], UI_WHOLE_SPRITE, 3);
    }
    text[1] = 0;
    for (layout = 0; layout < KEYBOARD_LAYOUTS; layout++) {
        for (row = 0; row < KEYBOARD_ROWS; row++) {
            gOv004_Keyboard->canvases[layout][row] = Ov004_CreateSpriteCanvas(UI_BOTTOM,
                                                                              gOv004_KeyRowSize.x,
                                                                              gOv004_KeyRowSize.y,
                                                                              0, &tiles, 0);
            index = row * KEYBOARD_COLUMNS;
            area.x = 0;
            for (column = 0; column < KEYBOARD_COLUMNS; column++, index++, area.x += KEY_PITCH) {
                text[0] = gOv004_KeyboardCharacters[layout][index];
                Ov004_DrawTextInBox(gOv004_Keyboard->canvases[layout][row], area.x, area.y,
                                    area.width, area.height, UI_TEXT_COLOR, UI_TEXT_CENTRED, text);
            }
            if (layout == 0) {
                gOv004_Keyboard->rows[row] = Ov004_AllocSprite(UI_BOTTOM, tiles, 1);
            }
        }
    }
    gOv004_Keyboard->cursor = Ov004_CreateCellSprite(UI_BOTTOM, CURSOR_CELL, 1);
    Ov004_SetSpriteEffect(gOv004_Keyboard->cursor, UI_WHOLE_SPRITE, UI_OAM_HIDDEN, 0);
    Ov004_SetSpritePriority(gOv004_Keyboard->cursor, UI_WHOLE_SPRITE, 2);
    gOv004_Keyboard->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideInKeyRow1, 0,
                                          UI_TASK_PRIORITY);
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 0, 0xc0);
}
