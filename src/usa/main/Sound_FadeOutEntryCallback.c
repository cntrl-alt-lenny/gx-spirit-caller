#include "../game/sound_playback.h"
#include "../game/sound_entry.h"

extern void Sound_StopAndRestore(struct SoundEntry *entry, int frames);

void Sound_FadeOutEntryCallback(void *entry, int frames) {
    Sound_StopAndRestore(entry, frames);
}
