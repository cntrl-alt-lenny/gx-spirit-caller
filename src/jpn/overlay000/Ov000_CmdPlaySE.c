/* PlaySE(sound): some sounds select bird calls, and two go on until they are stopped. */
#include "../game/ov000_story.h"

int Ov000_CmdPlaySE(int *args) {
    int sound = args[0];

    switch (sound) {
    case 0xc1:
    case 0xc2:
        Ov000_SetBirdAmbience(BIRDS_SEAGULLS);
        break;
    case 0xc4:
    case 0xc5:
        Ov000_SetBirdAmbience(BIRDS_OWLS);
        break;
    case 0xa0:
    case 0xb0:
        Ov000_PlayLoopSound(sound);
        break;
    default:
        PLAY_SOUND(sound);
        break;
    }
    return 1;
}
