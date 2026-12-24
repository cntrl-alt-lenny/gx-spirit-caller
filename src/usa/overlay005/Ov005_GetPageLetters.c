#include "../game/ov005_local.h"

/* The letters of a page, one after the other. */
const char *Ov005_GetPageLetters(Keyboard *keyboard, u32 page) {
    if (gSave.language == LANGUAGE_JAPANESE) {
        switch (page) {
        case PAGE_KANA:
            return gOv005_JapaneseLetters[0];
        case PAGE_LATIN:
            return GameText_Get(TEXT_KEYS);
        case PAGE_SYMBOLS:
            return GameText_Get(TEXT_KEYS + 2);
        case PAGE_KANJI:
            return keyboard->kanjiPage;
        }
    } else {
        return GameText_Get(page + TEXT_KEYS);
    }
    return 0;
}
