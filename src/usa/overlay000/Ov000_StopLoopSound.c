#include "../game/ov000_story.h"

void Ov000_StopLoopSound(void) {
    Script *script = &gOv000_Script;

    if (!gOv000_Script_StateFromWorkBase.state.loopSound) {
        return;
    }
    Sound_FadeOut(script->state.loopSound, 0);
    script->state.loopSound = 0;
}
