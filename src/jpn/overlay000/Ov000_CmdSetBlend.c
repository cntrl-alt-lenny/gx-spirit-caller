/* SetBlend(planes, weight, frames): mixes the planes with what is behind them; the first argument
 * is as in SetBright. No script uses it. */
#include "../game/ov000_story.h"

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
        Ov000_RemoveBlendPlanes(1, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
        Ov000_AddBlendPlanes(1, subPlanes, PLANE_BG0 | PLANE_BACKDROP);
        script->state.fadeScreens |= SCREEN_SUB;
    }
    mainPlanes = args[0] >> 8;
    if (mainPlanes) {
        Ov000_RemoveBlendPlanes(0, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
        Ov000_AddBlendPlanes(0, mainPlanes, PLANE_BG0 | PLANE_BACKDROP);
        script->state.fadeScreens |= SCREEN_MAIN;
    }
    script->state.fadeKind = SCRIPT_FADE_BLEND;
    return 1;
}
