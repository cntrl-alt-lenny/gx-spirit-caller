#include "../game/ov005_local.h"

/* Takes the spaces off both ends and moves the cursor to the end if it was behind it. */
int Ov005_TrimText(Keyboard *keyboard) {
    int isFound = 0;
    int first, last, i;

    if (keyboard->text[0] == 0) {
        return 0;
    }
    if (gSave.language == LANGUAGE_JAPANESE) {
        for (i = 0; i < getMaxLetters(keyboard); i++) {
            if (keyboard->text[i * 2] != 0
                && LETTER_AT(gOv005_LetterSpace) != LETTER_AT(&keyboard->text[i * 2])) {
                isFound = 1;
                break;
            }
        }
        first = i;
        for (i = getMaxLetters(keyboard) - 1; i >= 0; i--) {
            if (keyboard->text[i * 2] != 0
                && LETTER_AT(gOv005_LetterSpace) != LETTER_AT(&keyboard->text[i * 2])) {
                isFound = 1;
                break;
            }
        }
        last = i;
        if (first <= last) {
            for (i = 0; i < getMaxLetters(keyboard); i++) {
                if (i < last + 1 - first) {
                    keyboard->text[i * 2] = keyboard->text[(i + first) * 2];
                    keyboard->text[i * 2 + 1] = keyboard->text[(i + first) * 2 + 1];
                } else {
                    keyboard->text[i * 2] = 0;
                    keyboard->text[i * 2 + 1] = 0;
                }
            }
        }
        {
            int length = (u32)Runtime_GetStringLength(keyboard->text) / 2;

            if (keyboard->cursor > length) {
                keyboard->cursor = length;
            }
        }
        if (keyboard->cursor >= getMaxLetters(keyboard)) {
            keyboard->cursor = getMaxLetters(keyboard) - 1;
        }
    } else {
        for (first = 0; first < getMaxLetters(keyboard) * 2; first++) {
            if (keyboard->text[first] != 0 && keyboard->text[first] != ' ') {
                isFound = 1;
                break;
            }
        }
        for (last = getMaxLetters(keyboard) * 2 - 1; last >= 0; last--) {
            if (keyboard->text[last] != 0 && keyboard->text[last] != ' ') {
                isFound = 1;
                break;
            }
        }
        if (first <= last) {
            for (i = 0; i < getMaxLetters(keyboard) * 2; i++) {
                if (i < last + 1 - first) {
                    keyboard->text[i] = keyboard->text[i + first];
                    keyboard->widths[i] = keyboard->widths[i + first];
                } else {
                    keyboard->text[i] = 0;
                    keyboard->widths[i] = 0;
                }
            }
        }
        {
            int length = Runtime_GetStringLength(keyboard->text);

            if (keyboard->cursor > length) {
                keyboard->cursor = length;
            }
        }
        if (keyboard->cursor >= getMaxLetters(keyboard) * 2) {
            keyboard->cursor = getMaxLetters(keyboard) * 2 - 1;
        }
    }
    Ov005_DrawKeyboardText(keyboard);
    return isFound;
}
