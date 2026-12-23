#include "../game/ov018_core.h"

/* Darkens all colours equally. At the full amount the darkest of them becomes black. */
void Ov018_DarkenColours(u16 *src, u16 *dest, u32 countAndAmount) {
    int hue;
    int saturation;
    int value;
    int i;
    int lowest = 0x100;
    int count = (u16)countAndAmount;
    u16 *colour;
    int amount = (u16)(countAndAmount >> 16);
    int change;

    colour = src;
    for (i = 0; i < count; i++) {
        Ov018_Rgb555ToHsv(*colour, &hue, &saturation, &value);
        if (value < lowest) {
            lowest = value;
        }
        colour++;
    }

    change = lowest * amount;
    for (i = 0; i < count; i++) {
        Ov018_Rgb555ToHsv(*src, &hue, &saturation, &value);
        value -= change >> 8;
        *dest = Ov018_HsvToRgb555(hue, saturation, value);
        src++;
        dest++;
    }
}
