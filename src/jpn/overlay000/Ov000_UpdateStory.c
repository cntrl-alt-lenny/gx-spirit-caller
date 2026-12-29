/* One frame of the script and of what it shows. */
#include "../game/ov000_story.h"

void Ov000_UpdateStory(void) {
    if (Ov000_GetScript() != 0 && Ov000_IsScriptPaused() == 0 && Ov000_IsScriptDone() == 0) {
        Ov000_StepScript();
    }
    Ov000_UpdateWindow();
    Ov000_UpdatePortraits();
    Ov000_UpdateBackground();
    Ov000_UpdateScriptFades();
    Ov000_UpdateBirdAmbience();
}
