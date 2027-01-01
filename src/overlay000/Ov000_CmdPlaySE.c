/* PlaySE(sound): some sounds select bird calls, and two go on until they are stopped. */
#include "game/ov000_story.h"

int Ov000_CmdPlaySE(int *args) {
    int sound = args[0];

    switch (sound) {
    case SOUND_SEAGULL:
    case SOUND_SEAGULL_2:
        Ov000_SetBirdAmbience(BIRDS_SEAGULLS);
        break;
    case SOUND_OWL:
    case SOUND_OWL_2:
        Ov000_SetBirdAmbience(BIRDS_OWLS);
        break;
    case SOUND_BEACH_WAVES:
    case SOUND_WAVES:
        Ov000_PlayLoopSound(sound);
        break;
    default:
        PLAY_SOUND(sound);
        break;
    }
    return 1;
}
