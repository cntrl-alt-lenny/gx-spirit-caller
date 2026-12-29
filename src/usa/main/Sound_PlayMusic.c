#include "../game/scene2d.h"
#include "../game/sound_playback.h"

struct SoundEntry;

struct SoundEntry *Sound_PlayMusic(int music, int flags, int value, int fade) {
    return Sound_StartMusicWithOptionalLink(music, Sound_GetMusicLink(music, -1), flags, value, fade, 1);
}
