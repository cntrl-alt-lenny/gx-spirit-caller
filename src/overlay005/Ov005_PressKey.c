#include "game/ov005_local.h"

/* Writes a letter over the one under the cursor; a key of PAGE_KANA opens the page of its kanji
 * instead. The last letter of the longest text moves the cursor to OK. The result is not used. */
int Ov005_PressKey(Keyboard *keyboard, int key) {
    int wideLetter;
    const char *letters;
    int maxLetters;
    int isName;
    char old;
    u32 letter;

    if (gSave.language == LANGUAGE_JAPANESE) {
        letters = Ov005_GetPageLetters(keyboard, keyboard->page);
        if (letters[key * 2] != 0) {
            wideLetter = (u16)LETTER_AT(letters + key * 2);
        } else if (keyboard->page == PAGE_KANJI) {
            wideLetter = 0;
        } else {
            wideLetter = (u16)LETTER_AT(gOv005_LetterSpace);
        }
        if (keyboard->page == PAGE_KANA && wideLetter != LETTER_AT(gOv005_LetterSpace)
            && key < KANA_KEYS) {
            Ov005_MakeKanjiPage(keyboard,
                keyboard->column * KANA_ROWS + (keyboard->scroll + keyboard->row));
            Ov005_DrawKeys(keyboard, PAGE_KANJI);
            keyboard->kanaKey = keyboard->column * KANA_ROWS + (keyboard->scroll + keyboard->row);
            keyboard->scroll = 0;
            keyboard->column = 0;
            keyboard->row = 0;
            keyboard->page = PAGE_KANJI;
            Ov005_SetUpKeyScrollBar(keyboard);
            PLAY_SOUND(SOUND_TAB);
        } else {
            if (wideLetter != 0) {
                keyboard->text[keyboard->cursor * 2] = wideLetter >> 8;
                keyboard->text[keyboard->cursor * 2 + 1] = wideLetter;
                Ov005_DrawKeyboardText(keyboard);
                PLAY_SOUND(SOUND_DECIDE);
                isName = 0;
                if (IS_NAME(keyboard->kind)) {
                    isName = 1;
                }
                if (keyboard->cursor < (isName != 0 ? 10 : 12) - 1) {
                    keyboard->cursor++;
                } else {
                    keyboard->isOnButtons = 1;
                    keyboard->button = BUTTON_OK;
                }
            }
            if (keyboard->page == PAGE_KANJI) {
                Ov005_DrawKeys(keyboard, PAGE_KANA);
                keyboard->page = PAGE_KANA;
                keyboard->scroll = 0;
                keyboard->column = keyboard->kanaKey / KANA_ROWS;
                keyboard->row = keyboard->kanaKey % KANA_ROWS;
                keyboard->kanaKey = 0;
                Ov005_SetUpKeyScrollBar(keyboard);
                if (wideLetter == 0) {
                    PLAY_SOUND(SOUND_TAB);
                }
            }
        }
    } else {
        letters = Ov005_GetPageLetters(keyboard, keyboard->page);
        if (Runtime_GetStringLength(letters) > key) {
            key = letters[key];
        } else {
            key = ' ';
        }
        old = keyboard->text[keyboard->cursor];
        keyboard->text[keyboard->cursor] = key;
        isName = 0;
        if (IS_NAME(keyboard->kind)) {
            isName = 1;
        }
        maxLetters = isName != 0 ? 10 : 12;
        if (Text_GetWidth(keyboard->text, 12) > maxLetters * LETTER_WIDTH) {
            keyboard->text[keyboard->cursor] = old;
            PLAY_SOUND(SOUND_UNABLE);
            return 0;
        }
        if (key != ' ') {
            letter = (u8)key;
            keyboard->widths[keyboard->cursor] = Text_GetWidth((char *)&letter, 12);
        } else {
            keyboard->widths[keyboard->cursor] = SPACE_WIDTH;
        }
        Ov005_DrawKeyboardText(keyboard);
        PLAY_SOUND(SOUND_DECIDE);
        isName = 0;
        if (IS_NAME(keyboard->kind)) {
            isName = 1;
        }
        if (keyboard->cursor < (isName != 0 ? 10 : 12) * 2 - 1) {
            keyboard->cursor++;
        } else {
            keyboard->isOnButtons = 1;
            keyboard->button = BUTTON_OK;
        }
    }
    return 1;
}
