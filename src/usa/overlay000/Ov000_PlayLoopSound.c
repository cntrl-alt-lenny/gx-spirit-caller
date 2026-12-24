#include "../game/ov000_story.h"

void Ov000_PlayLoopSound(int sound) {
    Script *script = &gOv000_Script;

    if (data_ov000_021c8b60.state.loopSound == sound) {
        return;
    }
    Ov000_StopLoopSound();
    PLAY_SOUND(sound);
    script->state.loopSound = sound;
}
