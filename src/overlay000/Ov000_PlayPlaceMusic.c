/* The music for the part of the day; on the map the story can have one of its own. */
#include "game/ov000_story.h"

/* 15 to 17 are those of the parts of the day. */
#define MUSIC_DAY 15
#define MUSIC_LATE 18

void Ov000_PlayPlaceMusic(void) {
    Script *script = &gOv000_Script;
    int music = SysWork_GetPartOfDay() + MUSIC_DAY;

    if (GetSystemWork()->mapMusic && !script->state.place) {
        music = GetSystemWork()->mapMusic;
    } else if (SysWork_GetTimeSlot() == 15) {
        music = MUSIC_LATE;
    }
    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = music;
    Sound_PlayMusic(music, 1, 0, -1);
}
