/* StopSE(sound): -1 stops all. The other sounds, which end by themselves, are not stopped here but
 * played once more; that may be a mistake. */
#include "game/ov000_story.h"

int Ov000_CmdStopSE(int *args) {
    int sound = args[0];

    if (sound != -1) {
        switch (sound) {
        case SOUND_SEAGULL:
        case SOUND_SEAGULL_2:
        case SOUND_OWL:
        case SOUND_OWL_2:
            Ov000_SetBirdAmbience(BIRDS_NONE);
            break;
        case SOUND_BEACH_WAVES:
        case SOUND_WAVES:
            Ov000_StopLoopSound();
            break;
        default:
            PLAY_SOUND(sound);
            break;
        }
    } else {
        Sound_FadeOut(SOUND_GROUP(1), 0);
        Ov000_SetBirdAmbience(BIRDS_NONE);
        Ov000_StopLoopSound();
    }
    return 1;
}
