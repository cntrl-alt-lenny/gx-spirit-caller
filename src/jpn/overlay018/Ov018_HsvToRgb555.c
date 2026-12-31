#include "../game/ov018_core.h"

/* The reverse of Ov018_Rgb555ToHsv. */
u16 Ov018_HsvToRgb555(int hue, int saturation, int value) {
    int fraction = (hue * 6) % 360; /* the place within the sixth, of 360 */
    int fallingPart = saturation * fraction / 360;
    int risingPart = saturation * (360 - fraction) / 360;
    int low = value * (255 - saturation) / 255;
    int falling = value * (255 - fallingPart) / 255;
    int rising = value * (255 - risingPart) / 255;
    int r, g, b;

    switch (((hue << 8) / 60) >> 8) {
    case 0:
        r = value;
        g = rising;
        b = low;
        break;
    case 1:
        r = falling;
        g = value;
        b = low;
        break;
    case 2:
        r = low;
        g = value;
        b = rising;
        break;
    case 3:
        r = low;
        g = falling;
        b = value;
        break;
    case 4:
        r = rising;
        g = low;
        b = value;
        break;
    case 5:
        r = value;
        g = low;
        b = falling;
        break;
    default:
        b = g = r = 0;
        break;
    }

    if (r > 255) {
        r = 255;
    }
    if (g > 255) {
        g = 255;
    }
    if (b > 255) {
        b = 255;
    }
    return ((r >> 3) & 0x1f) | ((g << 2) & 0x3e0) | ((b << 7) & 0x7c00);
}
