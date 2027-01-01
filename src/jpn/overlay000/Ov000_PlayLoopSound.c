#include "../game/ov000_story.h"

void Ov000_PlayLoopSound(int sound) {
    Script *script = &gOv000_Script;

    if (gOv000_Script_StateFromWorkBase.state.loopSound == sound) {
        return;
    }
    Ov000_StopLoopSound();
    PLAY_SOUND(sound);
    script->state.loopSound = sound;
}
