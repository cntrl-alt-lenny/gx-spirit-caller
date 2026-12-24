#include "../game/ov004_core.h"

extern const u16 gOv004_Cp1252Letters[0x20];    /* from 0x80 on */

int Ov004_Cp1252ToUnicode(u8 *src, u16 *dst) {
    int i;

    for (i = 0; src[i] != 0; i++) {
        u8 letter = src[i];

        if (letter < 0x80 || letter >= 0xa0) {
            dst[i] = letter;
        } else {
            dst[i] = gOv004_Cp1252Letters[letter - 0x80];
        }
    }
    dst[i] = 0;
    return i;
}
