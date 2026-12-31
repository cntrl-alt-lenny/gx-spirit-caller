#include "../game/sound_playback.h"
#include "../game/sound_state.h"

struct SoundEntry;

/* Stops the entry at this address, then lets music that was set aside go on. */
void Sound_StopAndRestore(struct SoundEntry *entry, int frames) {
    if (entry == 0) {
        return;
    }
    Sound_StopLinkedEntries(entry, frames);
    Sound_ResumeWaitingMusic();
}
