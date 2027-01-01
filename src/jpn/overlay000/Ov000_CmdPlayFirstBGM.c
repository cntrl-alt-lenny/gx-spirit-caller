/* PlayFirstBGM(): the music that was there when the script began. */
#include "../game/ov000_story.h"

int Ov000_CmdPlayFirstBGM(int *args) {
    int music = gOv000_Script_StateBase.state.firstMusic;

    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = music;
    Sound_PlayMusic(music, 1, 0, -1);
    return 1;
}
