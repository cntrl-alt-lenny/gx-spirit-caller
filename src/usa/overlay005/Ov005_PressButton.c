#include "../game/ov005_local.h"

/* The text is good if it has a letter and no bad word. */
#define PRESS_OK() \
    if (Ov005_TrimText(keyboard)) { \
        if (keyboard->text[0] == 0) { \
            PLAY_SOUND(SOUND_UNABLE); \
            break; \
        } \
        if (Ov005_IsTextAllowed(keyboard, keyboard->text)) { \
            keyboard->isDone = 1; \
            PLAY_SOUND(SOUND_DECIDE); \
            if (keyboard->kind != KEYBOARD_CONFIRMED_NAME) { \
                return 1; \
            } \
            Ov005_OpenDialog(&gOv005_Dialog, DIALOG_YES_NO, GameText_Get(TEXT_IS_THIS_OK)); \
            keyboard->input = INPUT_DIALOG; \
            return 0; \
        } else { \
            PLAY_SOUND(SOUND_UNABLE); \
            Ov005_OpenDialog(&gOv005_Dialog, DIALOG_OK | DIALOG_SECOND_LOOK, \
                GameText_Get(TEXT_NAME_NOT_ALLOWED)); \
            keyboard->input = INPUT_DIALOG; \
        } \
    } else { \
        PLAY_SOUND(SOUND_UNABLE); \
    }

/* Left takes away a space at the end of the text, and right adds one there. */
int Ov005_PressButton(Keyboard *keyboard, u32 button) {
    int isName;

    if (gSave.language == LANGUAGE_JAPANESE) {
        switch (button) {
        case BUTTON_LEFT:
            if (LETTER_AT(gOv005_LetterSpace) == LETTER_AT(&keyboard->text[keyboard->cursor * 2])
                && LETTER_AT(&keyboard->text[keyboard->cursor * 2 + 2]) == 0) {
                keyboard->text[keyboard->cursor * 2] = 0;
                keyboard->text[keyboard->cursor * 2 + 1] = 0;
            }
            if (keyboard->cursor != 0) {
                keyboard->cursor--;
            }
            PLAY_SOUND(SOUND_DECIDE);
            break;
        case BUTTON_RIGHT:
            if (keyboard->text[keyboard->cursor * 2] == 0) {
                keyboard->text[keyboard->cursor * 2] = (u16)LETTER_AT(gOv005_LetterSpace) >> 8;
                keyboard->text[keyboard->cursor * 2 + 1] = LETTER_AT(gOv005_LetterSpace);
            }
            isName = 0;
            if (IS_NAME(keyboard->kind)) {
                isName = 1;
            }
            if (keyboard->cursor < (isName != 0 ? 10 : 12) - 1) {
                keyboard->cursor++;
            }
            PLAY_SOUND(SOUND_DECIDE);
            break;
        case BUTTON_DELETE:
            Ov005_EraseLetter(keyboard);
            break;
        case BUTTON_OK:
            PRESS_OK();
            break;
        }
    } else {
        switch (button) {
        case BUTTON_LEFT:
            if (keyboard->text[keyboard->cursor] == ' '
                && keyboard->text[keyboard->cursor + 1] == 0) {
                keyboard->text[keyboard->cursor] = 0;
                keyboard->widths[keyboard->cursor] = 0;
            }
            if (keyboard->cursor != 0) {
                keyboard->cursor--;
            }
            PLAY_SOUND(SOUND_DECIDE);
            break;
        case BUTTON_RIGHT:
            if (keyboard->text[keyboard->cursor] == 0) {
                int maxLetters;

                keyboard->text[keyboard->cursor] = ' ';
                isName = 0;
                if (IS_NAME(keyboard->kind)) {
                    isName = 1;
                }
                maxLetters = isName != 0 ? 10 : 12;
                if (Text_GetWidth(keyboard->text, 12) > maxLetters * LETTER_WIDTH) {
                    keyboard->text[keyboard->cursor] = 0;
                    PLAY_SOUND(SOUND_UNABLE);
                    return 0;
                }
                keyboard->widths[keyboard->cursor] = SPACE_WIDTH;
            }
            isName = 0;
            if (IS_NAME(keyboard->kind)) {
                isName = 1;
            }
            if (keyboard->cursor < (isName != 0 ? 10 : 12) * 2 - 1) {
                keyboard->cursor++;
            }
            PLAY_SOUND(SOUND_DECIDE);
            break;
        case BUTTON_DELETE:
            Ov005_EraseLetter(keyboard);
            break;
        case BUTTON_OK:
            PRESS_OK();
            break;
        }
    }
    return 0;
}
