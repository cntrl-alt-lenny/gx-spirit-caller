/* PlayLastBGM(): the music before this one. */
#include "../game/ov000_story.h"

int Ov000_CmdPlayLastBGM(int *args) {
    int music = gSharedState.lastMusic;

    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = music;
    Sound_PlayMusic(music, 1, 0, -1);
    return 1;
}
