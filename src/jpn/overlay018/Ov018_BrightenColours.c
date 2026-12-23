#include "../game/ov018_core.h"

/* Brightens all colours equally, by more the darker the darkest of them is. */
void Ov018_BrightenColours(u16 *src, u16 *dest, u32 countAndAmount) {
    int hue;
    int saturation;
    int value;
    int i;
    int lowest = 0x200;
    int count = (u16)countAndAmount;
    u16 *colour;
    int amount = (u16)(countAndAmount >> 16);
    int change;
    int brighter;

    colour = src;
    for (i = 0; i < count; i++) {
        Ov018_Rgb555ToHsv(*colour, &hue, &saturation, &value);
        if (value < lowest) {
            lowest = value;
        }
        colour++;
    }

    change = (0x200 - lowest) * amount;
    for (i = 0; i < count; i++) {
        Ov018_Rgb555ToHsv(*src, &hue, &saturation, &value);
        brighter = value + (change >> 8);
        if (brighter > 0x1ff) {
            brighter = 0x1ff;
        }
        value = brighter;
        *dest = Ov018_HsvToRgb555(hue, saturation, value);
        src++;
        dest++;
    }
}
