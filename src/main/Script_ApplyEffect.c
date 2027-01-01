#include "game/script_layers.h"
#include "game/script_views.h"
#include <nitro/g2.h>
#include <nitro/gx.h>

#include "game/script_objects.h"

extern void Blend_SetWeightsAndBrightness(volatile u16 *ptr, int first, int second, int firstWeight,
    int secondWeight, int brightness);

/* Writes the effect to the hardware: the brightness of both screens, a window (0 and 1 of the main
 * screen, 2 and 3 of the sub screen) or the blending of one of them (0: main). */
int Script_ApplyEffect(ScriptEffect *effect) {
    if (effect->active) {
        switch (effect->mode) {
        case SCRIPT_EFFECT_BRIGHTNESS:
            GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, (short)(effect->brightness.x >> 4));
            GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, (short)(effect->brightness.y >> 4));
            break;
        case SCRIPT_EFFECT_WINDOW: {
            int left = effect->windowStart.x >> 4;
            int top = effect->windowStart.y >> 4;
            int right = effect->windowEnd.x >> 4;
            int bottom = effect->windowEnd.y >> 4;

            switch (effect->window) {
            case 0:
                REG_WIN0H = ((left << 8) & 0xff00) | (right & 0xff);
                REG_WIN0V = ((top << 8) & 0xff00) | (bottom & 0xff);
                break;
            case 1:
                REG_WIN1H = ((left << 8) & 0xff00) | (right & 0xff);
                REG_WIN1V = ((top << 8) & 0xff00) | (bottom & 0xff);
                break;
            case 2:
                REG_DB_WIN0H = ((left << 8) & 0xff00) | (right & 0xff);
                REG_DB_WIN0V = ((top << 8) & 0xff00) | (bottom & 0xff);
                break;
            case 3:
                REG_DB_WIN1H = ((left << 8) & 0xff00) | (right & 0xff);
                REG_DB_WIN1V = ((top << 8) & 0xff00) | (bottom & 0xff);
                break;
            }
            if ((left <= 0 && right >= 256) || left >= right || top >= bottom) {
                effect->visible = 0;
            } else {
                effect->visible = 1;
            }
            Script_UpdateWindowPlanes(effect);
            break;
        }
        case SCRIPT_EFFECT_BLEND: {
            int firstWeight = effect->blend.x >> 4;
            int secondWeight = effect->blend.y >> 4;
            int brightness = effect->blend.z >> 4;
            int first = effect->blendFirst;
            int second = effect->blendSecond;

            switch (effect->engine) {
            case 0:
                switch (effect->blendType) {
                case 0:
                    G2x_SetBlendAlpha_(&REG_BLDCNT, first, second, firstWeight, secondWeight);
                    break;
                case 1:
                    Blend_SetWeightsAndBrightness(&REG_BLDCNT, first, second, firstWeight,
                        secondWeight, brightness);
                    break;
                }
                break;
            case 1:
                switch (effect->blendType) {
                case 0:
                    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, first, second, firstWeight, secondWeight);
                    break;
                case 1:
                    Blend_SetWeightsAndBrightness(&REG_DB_BLDCNT, first, second, firstWeight,
                        secondWeight, brightness);
                    break;
                }
                break;
            }
            break;
        }
        }
    }
    return 1;
}
