#include "game/ov011_core.h"

void Ov011_StopAmbientLoop(void) {
    Ov000_StopLoopSound();
}

/* Starts an ambient sound, unless it plays already. */
void Ov011_PlayAmbientLoop(int sound) {
    Ov000_PlayLoopSound(sound);
}

/* Waves, a forest or a volcano, and birds: what goes with the picture on the upper screen. On the
 * island there is no such sound. */
void Ov011_UpdateAmbience(int view) {
    if (GetSystemWork()->keepMusic & 2) {
        GetSystemWork()->keepMusic &= ~2;
        return;
    }
    if (view == VIEW_ISLAND) {
        Ov000_SetBirdAmbience(BIRDS_NONE);
        Ov011_StopAmbientLoop();
        return;
    }
    if (!Ov011_IsMapScriptIdle()) {
        return;
    }
    switch (view) {
    case VIEW_AREA: {
        int picture = gOv000_Story_Background.nextPicture;

        if (SysWork_GetPartOfDay() == DAY
                && (picture == PICTURE_HARBOUR || picture == PICTURE_LIGHT_HOUSE)) {
            Ov000_SetBirdAmbience(BIRDS_SEAGULLS);
        } else if (SysWork_GetPartOfDay() == NIGHT
                && (picture == PICTURE_PATH || picture == PICTURE_FOREST)) {
            Ov000_SetBirdAmbience(BIRDS_OWLS);
        } else {
            Ov000_SetBirdAmbience(BIRDS_NONE);
        }
        switch (picture) {
        case PICTURE_ROCKS:
        case PICTURE_COAST:
        case PICTURE_LAKE:
        case PICTURE_HARBOUR:
        case PICTURE_LIGHT_HOUSE:
            Ov011_PlayAmbientLoop(SOUND_WAVES);
            return;
        case PICTURE_BEACH:
            Ov011_PlayAmbientLoop(SOUND_BEACH_WAVES);
            return;
        case PICTURE_VOLCANO:
            Ov011_PlayAmbientLoop(SOUND_VOLCANO);
            return;
        case PICTURE_FOREST:
            if (SysWork_GetPartOfDay() == DAY) {
                Ov011_PlayAmbientLoop(SOUND_FOREST);
                return;
            }
            Ov011_StopAmbientLoop();
            return;
        default:
            Ov011_StopAmbientLoop();
            return;
        }
    }
    case VIEW_ISLAND:
        Ov000_SetBirdAmbience(BIRDS_NONE);
        Ov011_StopAmbientLoop();
        return;
    }
}

/* Starts the music for the part of the day, unless a script runs or the music has to go on. */
void Ov011_StartMusic(void) {
    if (Ov000_IsScriptDone() == 0) {
        return;
    }
    if (GetSystemWork()->keepMusic & 1) {
        GetSystemWork()->keepMusic &= ~1;
        return;
    }
    Ov000_PlayPlaceMusic();
}
