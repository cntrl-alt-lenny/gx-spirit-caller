#include "../game/ov005_local.h"

static inline int isName(Keyboard *keyboard) {
    int result = 0;

    if (IS_NAME(keyboard->kind)) {
        result = 1;
    }
    return result;
}

/* At the top of the lower screen; the question is on the upper one. Spaces at the start need extra room, because the function
 * that draws a text leaves them out. */
void Ov005_DrawKeyboardText(Keyboard *keyboard) {
    int tiles = (int)G2S_GetBG2CharPtr();
    u16 x = isName(keyboard) ? LETTER_WIDTH : 0;
    int i;

    MIi_CpuClearFast(0, (void *)(tiles + 2 * TILE_SIZE), 38 * TILE_SIZE);
    Text_InitArea(&gTextState, 19, 2);
    if (gSave.language != LANGUAGE_JAPANESE) {
        for (i = 0; i < (isName(keyboard) ? 10 : 12) * 2; i++) {
            if (keyboard->text[i] != ' ') {
                break;
            }
            x += SPACE_WIDTH;
        }
    }
    Text_Draw(&gTextState, keyboard->text, (char *)(tiles + 2 * TILE_SIZE), x + 1, 4, 12);
}
