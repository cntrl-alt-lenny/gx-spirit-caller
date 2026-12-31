#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* The fade count stays a full word through both calls and the ramp division. */

/* Negative frames: the partner plays on, and the entry stops at once. */
void Sound_StopLinkedEntries(SoundEntry *entry, int frames) {
    SoundEntry *link;

    if (!entry) {
        return;
    }
    if (entry->number < 0) {
        return;
    }
    if (frames < 0) { frames = 0; entry->link = (SoundEntry *)frames; }
    link = entry->link;
    if (link != 0) {
        Sound_StopEntry(link, frames);
    }
    Sound_StopEntry(entry, frames);
}
