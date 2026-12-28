#include <nitro/types.h>

/* Bits 6 and 7 of the blend control register choose the effect; the brightness is two registers
 * on. */
#define EFFECT_MASK 0xc0
#define EFFECT_BRIGHTER 0x80
#define EFFECT_DARKER 0xc0

/* Sets the brightness, negative for darker. The effect changes only from brighter to darker or
 * back; any other effect that is set stays. */
void Blend_UpdateBrightness(volatile u16 *reg, int brightness) {
    u16 control = *reg;

    if (brightness < 0) {
        if ((control & EFFECT_MASK) == EFFECT_BRIGHTER) {
            *reg = (control & ~EFFECT_MASK) | EFFECT_DARKER;
        }
        reg[2] = -brightness;
    } else {
        if ((control & EFFECT_MASK) == EFFECT_DARKER) {
            *reg = (control & ~EFFECT_MASK) | EFFECT_BRIGHTER;
        }
        reg[2] = brightness;
    }
}
