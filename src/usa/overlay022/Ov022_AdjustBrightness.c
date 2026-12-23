#include "../game/ov022_core.h"

/* Copies colours and changes the value (HSV) of each. The low half of the last argument is the
 * number of colours, the high half 0x100 + the change. */
void Ov022_AdjustBrightness(u16 *src, u16 *dest, u32 countAndChange) {
    int i = 0;
    int count = (u16)countAndChange;
    int biased = (u16)(countAndChange >> 16);
    int change = biased - 0x100;
    int h, s, v;

    for (; i < count; i++) {
        Ov022_Rgb555ToHsv(*src, &h, &s, &v);
        v += change;
        v = v <= 0 ? 0 : v;
        v = v > 255 ? 255 : v;
        *dest++ = Ov022_HsvToRgb555(h, s, v);
        src++;
    }
}
