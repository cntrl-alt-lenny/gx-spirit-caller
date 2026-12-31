#include "../game/ov005_local.h"

static inline int isName(Keyboard *keyboard) {
    int result = 0;

    if (IS_NAME(keyboard->kind)) {
        result = 1;
    }
    return result;
}

/* Text_Draw skips leading spaces. Reserve their width for all keyboards in non-Japanese languages. */
void Ov005_DrawKeyboardText(Keyboard *keyboard) {
    char *tiles = (char *)G2S_GetBG2CharPtr() + 2 * TILE_SIZE;
    u16 x = isName(keyboard) ? LETTER_WIDTH : 0;
    int i;

    MIi_CpuClearFast(0, tiles, 38 * TILE_SIZE);
    Text_InitArea(&gTextState, 19, 2);
    if (gSave.language != LANGUAGE_JAPANESE) {
        for (i = 0; i < (isName(keyboard) ? 10 : 12) * 2; i++) {
            if (keyboard->text[i] != ' ') {
                break;
            }
            x += SPACE_WIDTH;
        }
    }
    Text_Draw(&gTextState, keyboard->text, tiles, x + 1, 4, 12);
}
