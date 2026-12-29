#include "../game/ov004_values.h"
#include "../game/ov004_core.h"

int Ov004_Cp1252ToUnicode(const char *src, u16 *dst) {
    int i;

    for (i = 0; (u8)src[i] != 0; i++) {
        u8 letter = (u8)src[i];

        if (letter < 0x80 || letter >= 0xa0) {
            dst[i] = letter;
        } else {
            dst[i] = gOv004_Cp1252Letters[letter - 0x80];
        }
    }
    dst[i] = 0;
    return i;
}
