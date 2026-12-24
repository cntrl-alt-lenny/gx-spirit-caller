#include "ov004_wifi.h"

/* A text whose character at `index`, unless that is negative, becomes `digit`. */
u16 *Ov004_GetMessageWithDigit(MessageFile *file, int message, int index, int digit) {
    u16 *text = (u16 *)(file->texts + file->offsets[message & 0xffff]);

    if (index >= 0) {
        text[index] = digit + '0';
    }
    return text;
}
