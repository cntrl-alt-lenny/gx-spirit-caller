#include "../game/ov005_local.h"
#include <runtime/string.h>

/* The cursor starts behind the text. */
int Ov005_OpenKeyboard(Keyboard *keyboard) {
    char *source = keyboard->source;
    u32 kind = keyboard->kind;
    u32 letter;
    int i;

    MIi_CpuClearFast(0, &gOv005_Keyboard, sizeof(Keyboard));
    keyboard->source = source;
    keyboard->kind = kind;
    strcpy(keyboard->text, keyboard->source);
    Ov005_TrimText(keyboard);
    if (gSave.language == LANGUAGE_JAPANESE) {
        keyboard->cursor = (u32)Runtime_GetStringLength(keyboard->text) >> 1;
        if (keyboard->cursor >= MAX_LETTERS(keyboard)) {
            keyboard->cursor = MAX_LETTERS(keyboard) - 1;
        }
    } else {
        keyboard->cursor = Runtime_GetStringLength(keyboard->text);
        for (i = 0; i < keyboard->cursor; i++) {
            letter = (u8)keyboard->text[i];
            keyboard->widths[i] = Text_GetWidth((char *)&letter, 12);
            if (keyboard->text[i] == ' ') {
                keyboard->widths[i] = SPACE_WIDTH;
            }
        }
        if (keyboard->cursor >= MAX_LETTERS(keyboard) * 2) {
            keyboard->cursor = MAX_LETTERS(keyboard) * 2 - 1;
        }
    }
    Ov005_LoadKeyboardGraphics(keyboard);
    if (keyboard->rows > KEY_ROWS) {
        Ov005_SetUpKeyScrollBar(keyboard);
    }
    return 1;
}
