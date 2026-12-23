#include <nitro/types.h>

#define EFFECT_BRIGHTER 0x80
#define EFFECT_DARKER 0xc0

/* Makes the given planes brighter, or darker if brightness is negative. reg is the blend control
 * register. */
void func_0208e2f4(u16 *reg, s32 planes, s32 brightness) {
    if (brightness < 0) {
        reg[0] = planes | EFFECT_DARKER;
        reg[2] = -brightness;
    } else {
        reg[0] = planes | EFFECT_BRIGHTER;
        reg[2] = brightness;
    }
}
