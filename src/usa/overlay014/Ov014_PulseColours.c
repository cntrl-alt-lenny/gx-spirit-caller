#include "../game/ov014_core.h"

/* Writes some colours that become white and go back again, once in 64 frames. */
int Ov014_PulseColours(CharaMakeMenu *menu, u16 *dest, const u16 *colours, int count,
    int unused) {
    int phase = gSharedState.frame & 63;
    int i;

    for (i = 0; i < count; i++) {
        u16 red, green, blue;

        if (phase < 32) {
            int colour = *colours;

            red = colour & 31;
            green = (colour >> 5) & 31;
            blue = (colour >> 10) & 31;
            red = red + ((31 - red) * phase) / 32;
            green = green + ((31 - green) * phase) / 32;
            blue = blue + ((31 - blue) * phase) / 32;
        } else {
            int colour = *colours;

            blue = (colour >> 10) & 31;
            green = (colour >> 5) & 31;
            red = colour & 31;
            red = red + ((31 - red) * (64 - phase)) / 32;
            green = green + ((31 - green) * (64 - phase)) / 32;
            blue = blue + ((31 - blue) * (64 - phase)) / 32;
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
    return i;
}
