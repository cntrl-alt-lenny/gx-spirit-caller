#include "../game/ov004_core.h"

#define RED(colour) ((colour) & 31)
#define GREEN(colour) (((colour) >> 5) & 31)
#define BLUE(colour) (((colour) >> 10) & 31)

/* Copies colours, which get brighter for 32 frames and then darker again. */
void Ov004_PulsePalette(u16 *dst, const u16 *src, int count, int unused) {
    int i;
    int phase = gSharedState.frame & 63;

    for (i = 0; i < count; i++) {
        u16 red, green, blue;

        if (phase < 32) {
            red = RED(*src) + (31 - RED(*src)) * phase / 32;
            green = GREEN(*src) + (31 - GREEN(*src)) * phase / 32;
            blue = BLUE(*src) + (31 - BLUE(*src)) * phase / 32;
        } else {
            red = RED(*src) + (31 - RED(*src)) * (64 - phase) / 32;
            green = GREEN(*src) + (31 - GREEN(*src)) * (64 - phase) / 32;
            blue = BLUE(*src) + (31 - BLUE(*src)) * (64 - phase) / 32;
        }
        if (red > 31) {
            red = 31;
        }
        if (green > 31) {
            green = 31;
        }
        if (blue > 31) {
            blue = 31;
        }
        *dst++ = red | (green << 5) | (blue << 10);
        src++;
    }
}
