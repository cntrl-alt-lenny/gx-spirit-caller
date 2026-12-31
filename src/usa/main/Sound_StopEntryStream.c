#include "../game/sound_stream.h"

struct SoundStreamPlayer;

void Sound_StopEntryStream(struct SoundStreamPlayer **p, int fadeFrames) {
    struct SoundStreamPlayer *t = *p;
    if (t == 0) {
        return;
    }
    Sound_StopStream(t, fadeFrames);
}
