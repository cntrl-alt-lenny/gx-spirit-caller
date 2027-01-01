#include "game/ov005_local.h"

static inline void leaveKanjiPage(Keyboard *keyboard) {
    Ov005_DrawKeys(keyboard, PAGE_KANA);
    keyboard->page = PAGE_KANA;
    keyboard->scroll = 0;
    keyboard->column = keyboard->kanaKey / KANA_ROWS;
    keyboard->row = keyboard->kanaKey % KANA_ROWS;
    keyboard->kanaKey = 0;
    Ov005_SetUpKeyScrollBar(keyboard);
    PLAY_SOUND(SOUND_TAB);
}

/* KeyboardKeyStyle is 20 bytes. Only bytes 8 to 17 are read here.
 * This 26-byte view keeps the original halfword load order. The extra
 * padding is never accessed. */
extern const struct {
    KeyboardColours cursor;
    Button key;                     /* the area of a key; its place is not used */
    u16 pad12[4];
} gOv005_KeyboardColours;

/* After keyboard->page has changed. */
#define SHOW_PAGE() \
    Ov005_DrawKeys(keyboard, keyboard->page); \
    keyboard->scroll = 0; \
    keyboard->column = 0; \
    keyboard->row = 0; \
    Ov005_SetUpKeyScrollBar(keyboard); \
    PLAY_SOUND(SOUND_TAB)

/* Keys: the pad moves the cursor over the letters and the buttons, L and R turn the pages, X goes
 * to the buttons and back, A presses, B goes back, erases or leaves, START goes to OK. As long as a
 * key is held the touch screen does nothing. Returns 1 when the keyboard is finished. */
int Ov005_ReadKeyboardInput(Keyboard *keyboard) {
    ScrollBar *bar = &gOv005_ScrollBar;

    switch (keyboard->input) {
    case INPUT_KEYS:
        if (gKeys.held) {
            if (gKeys.repeated & KEY_DOWN) {
                if (keyboard->isOnButtons == 0) {
                    if (keyboard->row < KEY_ROWS - 1) {
                        keyboard->row++;
                        PLAY_SOUND(SOUND_CURSOR);
                    } else if (keyboard->scroll + KEY_ROWS < keyboard->rows) {
                        keyboard->scroll++;
                        Ov005_SetUpKeyScrollBar(keyboard);
                        PLAY_SOUND(SOUND_CURSOR);
                    } else if (gKeys.pressed) {
                        keyboard->isOnButtons = 1;
                        keyboard->button = keyboard->column / 2;
                        if (keyboard->button >= BUTTONS) {
                            keyboard->button = BUTTON_OK;
                        }
                        PLAY_SOUND(SOUND_CURSOR);
                    }
                }
            } else if (gKeys.repeated & KEY_UP) {
                if (keyboard->isOnButtons == 0) {
                    if (keyboard->row > 0) {
                        keyboard->row--;
                        PLAY_SOUND(SOUND_CURSOR);
                    } else if (keyboard->scroll > 0) {
                        keyboard->scroll--;
                        Ov005_SetUpKeyScrollBar(keyboard);
                        PLAY_SOUND(SOUND_CURSOR);
                    }
                } else {
                    keyboard->isOnButtons = 0;
                    keyboard->row = KEY_ROWS - 1;
                    keyboard->column = keyboard->button * 2;
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (gKeys.repeated & KEY_RIGHT) {
                if (keyboard->isOnButtons) {
                    keyboard->button++;
                    if (keyboard->button >= BUTTONS) {
                        keyboard->button = 0;
                    }
                } else {
                    keyboard->column++;
                    if (keyboard->column >= KEY_COLUMNS) {
                        keyboard->column = 0;
                    }
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (gKeys.repeated & KEY_LEFT) {
                if (keyboard->isOnButtons) {
                    keyboard->button--;
                    if (keyboard->button < 0) {
                        keyboard->button = BUTTONS - 1;
                    }
                } else {
                    keyboard->column--;
                    if (keyboard->column < 0) {
                        keyboard->column = KEY_COLUMNS - 1;
                    }
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (gKeys.pressed & KEY_L) {
                if (keyboard->page == PAGE_KANJI) {
                    keyboard->page = PAGE_KANA;
                }
                keyboard->page++;
                if (keyboard->page > PAGES - 1) {
                    keyboard->page = 0;
                }
                SHOW_PAGE();
            } else if (gKeys.pressed & KEY_R) {
                if (keyboard->page == PAGE_KANJI) {
                    keyboard->page = PAGE_KANA;
                }
                keyboard->page--;
                if (keyboard->page < 0) {
                    keyboard->page = PAGES - 1;
                }
                SHOW_PAGE();
            } else if (gKeys.pressed & KEY_X) {
                keyboard->isOnButtons = 1 - keyboard->isOnButtons;
                PLAY_SOUND(SOUND_CURSOR);
            } else if (gKeys.pressed & KEY_A) {
                if (keyboard->isOnButtons) {
                    return Ov005_PressButton(keyboard, keyboard->button);
                }
                Ov005_PressKey(keyboard,
                    (keyboard->scroll + keyboard->row) * KEY_COLUMNS + keyboard->column);
            } else if (gKeys.pressed & KEY_B) {
                if (keyboard->isOnButtons) {
                    keyboard->isOnButtons = 0;
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (keyboard->page == PAGE_KANJI) {
                    leaveKanjiPage(keyboard);
                } else if (keyboard->text[0]) {
                    Ov005_EraseLetter(keyboard);
                } else if ((int)keyboard->kind < KEYBOARD_FIRST_NAME) {     /* (int) to match */
                    PLAY_SOUND(SOUND_RETURN);
                    return 1;
                } else {
                    PLAY_SOUND(SOUND_UNABLE);
                }
            } else if (gKeys.pressed & KEY_START) {
                keyboard->isOnButtons = 1;
                keyboard->button = BUTTON_OK;
                PLAY_SOUND(SOUND_CURSOR);
            }
        } else {
            int row, column, y, x, i, j;
            Button *tab;
            Button key;

            key = gOv005_KeyboardColours.key;
            if (keyboard->rows > KEY_ROWS) {
                Ov005_UpdateScrollBar(bar);
                keyboard->scroll = bar->value;
                keyboard->thumbY = Ov005_GetScrollThumbPosition(bar);
            }
            for (row = 0, y = KEYS_Y; row < KEY_ROWS; row++, y += KEY_HEIGHT) {
                for (column = 0, x = KEYS_X; column < KEY_COLUMNS; column++, x += KEY_WIDTH) {
                    key.x = x;
                    key.y = y;
                    if (Ov005_IsReleaseInRect(keyboard, &key)) {
                        Ov005_PressKey(keyboard,
                            (keyboard->scroll + row) * KEY_COLUMNS + column);
                        return 0;
                    }
                }
            }
            for (i = 0; i < BUTTONS; i++) {
                if (Ov005_IsReleaseInRect(keyboard, &gOv005_KeyboardButtons[i + BUTTON_ACTIONS])) {
                    return Ov005_PressButton(keyboard, i);
                }
            }
            if (gSave.language == LANGUAGE_JAPANESE && keyboard->page == PAGE_KANJI) {
                if (Ov005_IsReleaseInRect(keyboard, &gOv005_KanjiPageEdge)) {
                    leaveKanjiPage(keyboard);
                }
                if (Ov005_IsReleaseInRect(keyboard, &gOv005_KanjiPageBack)) {
                    leaveKanjiPage(keyboard);
                }
            }
            for (j = 0, tab = gOv005_KeyboardButtons; j < PAGES; tab++, j++) {
                if (Ov005_IsReleaseInRect(keyboard, tab)) {
                    int isNewPage = 0;

                    if (gSave.language == LANGUAGE_JAPANESE) {
                        switch (keyboard->page) {
                        case PAGE_KANA:
                        case PAGE_KANJI:
                            if (j != PAGE_KANA) {
                                keyboard->page = j;
                                isNewPage = 1;
                            }
                            break;
                        case PAGE_LATIN:
                            if (j != PAGE_LATIN) {
                                keyboard->page = j;
                                isNewPage = 1;
                            }
                            break;
                        case PAGE_SYMBOLS:
                            if (j != PAGE_SYMBOLS) {
                                keyboard->page = j;
                                isNewPage = 1;
                            }
                            break;
                        }
                    } else if (keyboard->page != j) {
                        keyboard->page = j;
                        isNewPage = 1;
                    }
                    if (isNewPage) {
                        SHOW_PAGE();
                    }
                }
            }
            if (Ov005_IsReleaseInRect(keyboard, gOv005_KeyboardCommandButtons)
                && (int)keyboard->kind < KEYBOARD_FIRST_NAME) {     /* (int) to match */
                PLAY_SOUND(SOUND_RETURN);
                return 1;
            }
        }
        break;
    case INPUT_DIALOG:
        if (Ov005_UpdateDialog(&gOv005_Dialog)) {
            keyboard->input = INPUT_DIALOG_CLOSES;
        }
        Ov005_AddDialogSprites(&gOv005_Dialog);
        break;
    case INPUT_DIALOG_CLOSES:
        if (Ov005_CloseDialog(&gOv005_Dialog)) {
            if (keyboard->kind == KEYBOARD_CONFIRMED_NAME
                && (gOv005_Dialog.flags & DIALOG_BUTTONS) == DIALOG_YES_NO) {
                /* Not CHOICE_NO; a comparison does not match. */
                if (CHOICE_NO - gOv005_Dialog.choice) {
                    return 1;
                }
            }
            keyboard->input = INPUT_KEYS;
        }
        break;
    }
    return 0;
}
