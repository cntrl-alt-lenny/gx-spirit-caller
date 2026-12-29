#include "../game/sound_playback.h"
#include "../game/sound_state.h"

extern unsigned char gSoundEntries_Last[];

/* Match the sound index before or after a variation was chosen. */
int Sound_VisitEntriesById(unsigned int id, void (*callback)(void *, int), int frames) {
    SoundEntry *entry;
    int i;
    int found;

    found = 0;
    if (id > 0xffff) {
        if ((id & SOUND_ID_FULL) == 0) {
            if (id < (unsigned int)gSoundEntries || id > (unsigned int)gSoundEntries_Last) {
                return 0;
            }
            id = ((SoundEntry *)id)->id;
        }
        id = (unsigned short)id;
    }

    entry = gSoundEntries;
    for (i = 0; i < SOUND_ENTRIES; i++) {
        if (entry->number >= 0) {
            if ((unsigned short)entry->id == id || entry->requestedIndex == id) {
                callback(entry, frames);
                found++;
            }
        }
        entry++;
    }

    return found > 0;
}
