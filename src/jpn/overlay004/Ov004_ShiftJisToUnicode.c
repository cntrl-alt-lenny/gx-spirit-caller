#include "../game/ov004_core.h"

extern const u16 gOv004_ShiftJisLetters[];
#define SHIFT_JIS_LETTERS 0x2c10
#define SHIFT_JIS_ROW 188                       /* second bytes: 0x40 to 0xfc without 0x7f */

/* Returns the number of letters with the zero at the end. A letter without a match becomes "?". */
int Ov004_ShiftJisToUnicode(const char *src, u16 *dst) {
    int count = 0;
    int i = count;

    while ((u8)src[i] != 0) {
        u32 first = (u8)src[i];
        const char *at = src + i;

        if (first < 0x80) {
            dst[count++] = first;
        } else if (first >= 0xa0 && first <= 0xdf) {
            dst[count++] = ((first - 0x40) & 0xff) | 0xff00;    /* half-width katakana */
        } else if (first <= 0xfc && (u8)at[1] >= 0x40 && (u8)at[1] <= 0xfc) {
            int second = (u8)at[1];
            int index;
            u16 letter = 0;
            int row = first;

            if (row >= 0xe0) {
                index = (row - 0xc1) * SHIFT_JIS_ROW;
            } else {
                index = (row - 0x81) * SHIFT_JIS_ROW;
            }
            if (second >= 0x80) {
                index += second - 0x41;
            } else {
                index += second - 0x40;
            }
            if (index < SHIFT_JIS_LETTERS) {
                letter = gOv004_ShiftJisLetters[index];
            }
            if (letter == 0) {
                letter = '?';
            }
            dst[count++] = letter;
            i++;
        } else {
            dst[count++] = '?';
        }
        i++;
    }
    dst[count] = 0;
    return count + 1;
}
