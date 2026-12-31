#include "../game/ov011_core.h"

/* Start the chosen story script and return the duel field for the current spot. */
int Ov011_StartStoryAndGetSpotField(void) {
    u32 time;

    StoryEvent_PreviewScript(&gOv011_Map.script);
    Story_PrepareScript();
    Ov000_StartScript(SCRIPT_WORK()->script);
    time = SysWork_GetTime();
    return Ov011_GetSpotField(gOv011_MapScene.work.area, gOv011_MapScene.work.spot, time);
}
