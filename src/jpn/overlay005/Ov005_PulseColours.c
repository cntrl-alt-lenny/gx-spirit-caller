#include "../game/ov005_local.h"

/* A part of the way from a colour channel to white. */
#define CHANNEL(shift) ((*colours >> (shift)) & 31)
#define TO_WHITE(shift, part) \
    (CHANNEL(shift) + (31 - CHANNEL(shift)) * (part) / 32)

/* Writes the colours for this frame: to white and back in 64 frames. The first parameter
 * and the last one are not read. */
int Ov005_PulseColours(Keyboard *keyboard, u16 *dest, const u16 *colours, int count, int unused) {
    int phase = gSharedState.frame & 63;
    int i;

    for (i = 0; i < count; i++) {
        u16 r, g, b;

        if (phase < 32) {
            r = TO_WHITE(0, phase);
            g = TO_WHITE(5, phase);
            b = TO_WHITE(10, phase);
        } else {
            r = TO_WHITE(0, 64 - phase);
            g = TO_WHITE(5, 64 - phase);
            b = TO_WHITE(10, 64 - phase);
        }
        if (r > 31) {
            r = 31;
        }
        if (g > 31) {
            g = 31;
        }
        if (b > 31) {
            b = 31;
        }
        *dest++ = r | (g << 5) | (b << 10);
        colours++;
    }
    return i;
}
