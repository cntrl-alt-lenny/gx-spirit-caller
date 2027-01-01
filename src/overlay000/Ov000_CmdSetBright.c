/* SetBright(planes, brightness, frames): the planes of the sub engine, and of the main one in the
 * next byte. */
#include "game/ov000_story.h"

int Ov000_CmdSetBright(int *args) {
    Script *script = &gOv000_Script;
    int mainPlanes;

    gOv000_Script_StateBase.state.brightFrom = gOv000_Script_StateBase.state.brightTo;
    gOv000_Script_StateBase.state.brightTo = args[1];
    gOv000_Script_StateBase.state.fadeLeft = 255;
    script->state.fadeStep = args[2] ? 255 / args[2] : 255;
    script->state.fadeScreens = 0;
    if (args[0] & 0xff) {
        Ov000_RemoveBrightPlanes(SCREEN_SUB, PLANES_AND_BACKDROP);
        Ov000_AddBrightPlanes(SCREEN_SUB, (args[0] & 0xff) | PLANE_BACKDROP);
        script->state.fadeScreens |= ENGINE_SUB;
    }
    mainPlanes = args[0] >> 8;
    if (mainPlanes) {
        Ov000_RemoveBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
        Ov000_AddBrightPlanes(SCREEN_MAIN, mainPlanes | PLANE_BACKDROP);
        script->state.fadeScreens |= ENGINE_MAIN;
    }
    script->state.fadeKind = SCRIPT_FADE_BRIGHTNESS;
    return 1;
}
