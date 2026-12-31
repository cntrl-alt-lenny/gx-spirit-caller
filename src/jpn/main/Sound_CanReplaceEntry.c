#include "../game/sound_state.h"

/* May this identifier take the entry over? Yes if the entry is free, or the identifier's priority
 * value is not below that of the entry's sound. */
int Sound_CanReplaceEntry(int id, int number) {
    SoundEntry *entry;
    int playingIndex;           /* of the definition of the entry's sound */
    SoundDef *defs;
    int priority;
    int entryPriority;

    entry = &gSoundEntries[number];
    if (entry->number < 0) {
        return 1;
    }

    playingIndex = (unsigned short)entry->id;
    defs = gSound.defs;
    priority = defs[(unsigned short)id].priority & 0x7f;
    entryPriority = defs[playingIndex].priority & 0x7f;
    return priority >= entryPriority;
}
