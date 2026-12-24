#include "../game/ov005_local.h"

/* Takes out the letter under the cursor, or the one before it if the cursor is behind the text. */
void Ov005_EraseLetter(Keyboard *keyboard) {
    int isInside = 0;
    int i, j, k, l;

    if (gSave.language == LANGUAGE_JAPANESE) {
        if (keyboard->cursor != 0) {
            for (i = keyboard->cursor; i < getMaxLetters(keyboard); i++) {
                if (keyboard->text[i * 2] != 0) {
                    isInside = 1;
                    break;
                }
            }
            if (isInside == 0) {
                keyboard->cursor--;
            }
        }
        keyboard->text[keyboard->cursor * 2] = 0;
        keyboard->text[keyboard->cursor * 2 + 1] = 0;
        for (j = keyboard->cursor; j < getMaxLetters(keyboard); j++) {
            keyboard->text[j * 2] = keyboard->text[(j + 1) * 2];
            keyboard->text[j * 2 + 1] = keyboard->text[(j + 1) * 2 + 1];
        }
    } else {
        if (keyboard->cursor != 0) {
            for (k = keyboard->cursor; k < getMaxLetters(keyboard) * 2; k++) {
                if (keyboard->text[k] != 0) {
                    isInside = 1;
                    break;
                }
            }
            if (isInside == 0) {
                keyboard->cursor--;
            }
        }
        keyboard->text[keyboard->cursor] = 0;
        keyboard->widths[keyboard->cursor] = 0;
        for (l = keyboard->cursor; l < getMaxLetters(keyboard) * 2; l++) {
            keyboard->text[l] = keyboard->text[l + 1];
            keyboard->widths[l] = keyboard->widths[l + 1];
        }
    }
    Ov005_DrawKeyboardText(keyboard);
    PLAY_SOUND(SOUND_UNABLE);
}
