#include "../game/ov022_core.h"

/* Copies colours and changes the saturation (HSV) of each. The low half of the last argument is the
 * number of colours, the high half 0x100 + the change. */
void Ov022_AdjustSaturation(u16 *src, u16 *dest, u32 countAndChange) {
    int i = 0;
    int count = (u16)countAndChange;
    int biased = (u16)(countAndChange >> 16);
    int change = biased - 0x100;
    int h, s, v;

    for (; i < count; i++) {
        Ov022_Rgb555ToHsv(*src, &h, &s, &v);
        s += change;
        s = s <= 0 ? 0 : s;
        s = s > 255 ? 255 : s;
        *dest++ = Ov022_HsvToRgb555(h, s, v);
        src++;
    }
}
