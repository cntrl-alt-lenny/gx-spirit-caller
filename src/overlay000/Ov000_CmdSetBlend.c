/* SetBlend(planes, weight, frames): mixes the planes with what is behind them; the first argument
 * is as in SetBright. No script uses it. */
#include "game/ov000_story.h"

int Ov000_CmdSetBlend(int *args) {
    Script *script = &gOv000_Script;
    int subPlanes, mainPlanes;

    gOv000_Script_StateBase.state.blendFrom = gOv000_Script_StateBase.state.blendTo;
    gOv000_Script_StateBase.state.blendTo = args[1];
    gOv000_Script_StateBase.state.fadeLeft = 255;
    script->state.fadeStep = args[2] ? 255 / args[2] : 255;
    script->state.fadeScreens = 0;
    subPlanes = args[0] & 0xff;
    if (subPlanes) {
        Ov000_RemoveBlendPlanes(SCREEN_SUB, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
        Ov000_AddBlendPlanes(SCREEN_SUB, subPlanes, PLANE_BG0 | PLANE_BACKDROP);
        script->state.fadeScreens |= ENGINE_SUB;
    }
    mainPlanes = args[0] >> 8;
    if (mainPlanes) {
        Ov000_RemoveBlendPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
        Ov000_AddBlendPlanes(SCREEN_MAIN, mainPlanes, PLANE_BG0 | PLANE_BACKDROP);
        script->state.fadeScreens |= ENGINE_MAIN;
    }
    script->state.fadeKind = SCRIPT_FADE_BLEND;
    return 1;
}
