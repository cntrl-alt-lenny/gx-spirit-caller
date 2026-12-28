#include <nitro/types.h>

#define EFFECT_BRIGHTER 0x80
#define EFFECT_DARKER 0xc0

/* Sets both groups of planes and their weights for blending, and the brightness: negative is
 * darker. reg is the blend control register; the weights and the brightness are in the two after
 * it. */
void Blend_SetWeightsAndBrightness(volatile u16 *reg, int topPlanes, int bottomPlanes, int topWeight, int bottomWeight,
                   int brightness) {
    reg[1] = topWeight | (bottomWeight << 8);
    if (brightness < 0) {
        reg[0] = topPlanes | EFFECT_DARKER | (bottomPlanes << 8);
        reg[2] = -brightness;
    } else {
        reg[0] = topPlanes | EFFECT_BRIGHTER | (bottomPlanes << 8);
        reg[2] = brightness;
    }
}
