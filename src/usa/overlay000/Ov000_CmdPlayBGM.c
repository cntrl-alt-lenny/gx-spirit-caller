/* PlayBGM(music): -1 is the music of the place. */
#include "../game/ov000_story.h"

#define MUSIC_ROOM 0x23

int Ov000_CmdPlayBGM(int *args) {
    int music = args[0];
    Script *script = &gOv000_Script;

    if (music == -1) {
        switch (script->state.place) {
        case STORY_PLACE_ROOM:
            gSharedState.lastMusic = gSharedState.music;
            gSharedState.music = MUSIC_ROOM;
            Sound_PlayMusic(MUSIC_ROOM, 1, 0, -1);
            break;
        case STORY_PLACE_MAP:
        case STORY_PLACE_ACADEMY:
            Ov000_PlayPlaceMusic();
            break;
        }
    } else {
        gSharedState.lastMusic = gSharedState.music;
        gSharedState.music = music;
        Sound_PlayMusic(music, 1, 0, -1);
    }
    return 1;
}
