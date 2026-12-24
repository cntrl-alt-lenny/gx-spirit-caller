#include "../game/ov008_core.h"

/* Colours that get lighter, up to white, and dark again in 64 frames. Nothing uses the last
 * argument. */
void Ov008_PulseColours(u16 *dest, const u16 *colours, int count, int unused) {
    int i;
    int phase = data_02103fcc.frame & 63;

    for (i = 0; i < count; i++) {
        u16 red, green, blue;

        if (phase < 32) {
            red = (*colours & 31) + (31 - (*colours & 31)) * phase / 32;
            green = ((*colours >> 5) & 31) + (31 - ((*colours >> 5) & 31)) * phase / 32;
            blue = ((*colours >> 10) & 31) + (31 - ((*colours >> 10) & 31)) * phase / 32;
        } else {
            red = (*colours & 31) + (31 - (*colours & 31)) * (64 - phase) / 32;
            green = ((*colours >> 5) & 31) + (31 - ((*colours >> 5) & 31)) * (64 - phase) / 32;
            blue = ((*colours >> 10) & 31) + (31 - ((*colours >> 10) & 31)) * (64 - phase) / 32;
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
        *dest++ = red | (green << 5) | (blue << 10);
        colours++;
    }
}
