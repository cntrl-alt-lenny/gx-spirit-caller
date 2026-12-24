#include "../game/ov006_core.h"

/* The section of a name by its first letter, in ASCII or Shift-JIS, or -1. */
int Ov006_GetLetterSection(CardStore *store, int letter) {
    u16 key;
    int index;

    if ((u32)letter < 0x100) {
        return gOv006_AsciiSections[letter];
    }
    key = ((letter >> 8) & 0xff) | ((u8)letter << 8);
    index = Array_FindSorted(&key, gOv006_LetterTables[LETTERS], LETTER_COUNT, sizeof(u16),
        Ov006_CompareLetters);
    if (index >= LETTER_COUNT) {
        return -1;
    }
    return ((s8 *)gOv006_LetterTables[LETTER_SECTIONS])[index] - 1;
}
