#include "../game/ov005_local.h"

/* Fills PAGE_KANJI: the other forms of the kana, and then all kanji whose first reading starts with
 * it. Shift-JIS has them in the order of the kana, so the code of the first one is enough. Returns
 * their number. */
int Ov005_MakeKanjiPage(Keyboard *keyboard, int kanaKey) {
    char **kana = gOv005_KanaOfKeys;
    int count = 0;
    int code;
    int end;
    int result;

    while (kana[kanaKey][count * 2] != 0) {
        keyboard->kanjiPage[count * 2] = kana[kanaKey][count * 2];
        keyboard->kanjiPage[count * 2 + 1] = kana[kanaKey][count * 2 + 1];
        count++;
    }
    code = LETTER_AT(gOv005_KanjiRanges + kanaKey * 2);
    end = LETTER_AT(gOv005_KanjiRanges + (kanaKey * 2 + 2));
    for (; code < end; code++) {
        int low = code & 0xff;

        /* These are no letters in Shift-JIS. */
        if (low == 0x7f) {
            continue;
        }
        if (low < 0x40 || low >= 0xfd) {
            code += (u8)(0x40 - low) - 1;
            continue;
        }
        keyboard->kanjiPage[count * 2] = code >> 8;
        keyboard->kanjiPage[count * 2 + 1] = low;
        count++;
    }
    result = count;
    for (; count < KANJI_PAGE_KEYS; count++) {
        keyboard->kanjiPage[count * 2] = 0;
        keyboard->kanjiPage[count * 2 + 1] = 0;
    }
    return result;
}
