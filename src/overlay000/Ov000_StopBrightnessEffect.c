#include "game/ov000_story.h"

/* Ends the effect of the planes if it changes their brightness; blending stays. The original reads
 * the registers without volatile. */
void Ov000_StopBrightnessEffect(int screen) {
    switch (screen) {
    case SCREEN_MAIN: {
        u16 *reg = (u16 *)&REG_BLDCNT;

        if ((u32)(((*reg & BLDCNT_EFFECT) >> 6) - 2) <= 1) {
            *reg &= ~BLDCNT_EFFECT;
        }
        break;
    }
    case SCREEN_SUB: {
        u16 *reg = (u16 *)&REG_DB_BLDCNT;

        if ((u32)(((*reg & BLDCNT_EFFECT) >> 6) - 2) <= 1) {
            *reg &= ~BLDCNT_EFFECT;
        }
        break;
    }
    }
}
