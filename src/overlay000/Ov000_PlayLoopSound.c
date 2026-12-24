#include "game/ov000_story.h"

void Ov000_PlayLoopSound(int sound) {
    Script *script = &gOv000_Script;

    if (data_ov000_021c8c40.state.loopSound == sound) {
        return;
    }
    Ov000_StopLoopSound();
    PLAY_SOUND(sound);
    script->state.loopSound = sound;
}
