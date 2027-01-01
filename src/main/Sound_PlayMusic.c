#include "game/scene2d.h"
#include "game/sound_playback.h"

struct SoundEntry;

struct SoundEntry *Sound_PlayMusic(int music, int options, int fadeInFrames, int fadeOutFrames) {
    return Sound_StartMusicWithOptionalLink(music, Sound_GetMusicLink(music, -1), options,
        fadeInFrames, fadeOutFrames, 1);
}
