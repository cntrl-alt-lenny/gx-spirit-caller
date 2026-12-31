#include "../game/ov020_core.h"

/* The reverse of Ov020_Rgb555ToHsv. */
u16 Ov020_HsvToRgb555(int hue, int saturation, int value) {
    int scaledHue = hue * 6;
    int fraction = scaledHue % 360; /* the place within the sixth, of 360 */
    int sixth = ((hue << 8) / 60) >> 8;

    int low = (value * (255 - saturation)) / 255;
    int falling = (value * (255 - (saturation * fraction) / 360)) / 255;
    int rising = (value * (255 - (saturation * (360 - fraction)) / 360)) / 255;

    int r, b, g;

    b = low;

    switch (sixth) {
    case 0:
        r = value;
        g = rising;
        break;
    case 1:
        r = falling;
        g = value;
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
        r = 0;
        g = 0;
        b = 0;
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

    return (u16)(((r >> 3) & 0x1f) | ((g << 2) & 0x3e0) | ((b << 7) & 0x7c00));
}
