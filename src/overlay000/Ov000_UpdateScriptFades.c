/* One frame of the fade that SetBright or SetBlend has started. */
#include "game/ov000_story.h"

/* From one value to another; fast at first, then slower. */
#define FADE_VALUE(from, to, left) \
    ((((to) - (from)) * SINE(((255 - (left)) << 14) / 255) >> 12) + (from))

int Ov000_UpdateScriptFades(void) {
    Script *script = &gOv000_Script;
    int left, value;

    if (gOv000_Script_StateBase.state.fadeLeft) {
        left = script->state.fadeLeft - script->state.fadeStep;
        if (left < 0) {
            left = 0;
        }
        switch (script->state.fadeKind) {
        case SCRIPT_FADE_BRIGHTNESS:
            value = FADE_VALUE(script->state.brightFrom, script->state.brightTo, left);
            if (script->state.fadeScreens & ENGINE_SUB) {
                Ov000_SetBrightness(SCREEN_SUB, value);
            }
            if (script->state.fadeScreens & ENGINE_MAIN) {
                Ov000_SetBrightness(SCREEN_MAIN, value);
            }
            break;
        case SCRIPT_FADE_BLEND:
            value = FADE_VALUE(script->state.blendFrom, script->state.blendTo, left);
            if (script->state.fadeScreens & ENGINE_SUB) {
                Ov000_SetBlendWeights(SCREEN_SUB, value, 16 - value);
            }
            if (script->state.fadeScreens & ENGINE_MAIN) {
                Ov000_SetBlendWeights(SCREEN_MAIN, value, 16 - value);
            }
            break;
        }
        script->state.fadeLeft = left;
    }
    return 1;
}
