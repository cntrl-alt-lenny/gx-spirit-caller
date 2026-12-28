#include "../game/sound_state.h"

extern unsigned char gSoundEntries_Last[];

/* Accept an entry address or search the active entries by identifier. */
SoundEntry *Sound_FindEntry(int id) {
    SoundEntry *entry = gSoundEntries;
    int i;
    unsigned short key;

    if ((unsigned int)id > 0xffff && !(id & SOUND_ID_FULL)) {
        if ((unsigned int)id < (unsigned int)gSoundEntries ||
            (unsigned int)id > (unsigned int)gSoundEntries_Last) {
            return 0;
        }
        return (SoundEntry *)id;
    }
    key = id;
    for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
        if (entry->number >= 0) {
            if ((unsigned short)entry->id == key || entry->requestedIndex == key) {
                return entry;
            }
        }
    }
    return 0;
}
