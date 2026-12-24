#include "game/ov000_story.h"

void Ov000_StopLoopSound(void) {
    Script *script = &gOv000_Script;

    if (!data_ov000_021c8c40.state.loopSound) {
        return;
    }
    Sound_FadeOut(script->state.loopSound, 0);
    script->state.loopSound = 0;
}
