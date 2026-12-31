#include "../game/sound_state.h"

/* Sets the volume of one sound, or of each playing sound of a group (SOUND_ALL_...). The last
 * group here is the effects with SOUND_DEF_MARKED. Returns 0 if the single sound is not found. */
int Sound_SetVolume(int id, int volume, unsigned short frames) {
    unsigned int group = id - SOUND_ALL_MUSIC;
    SoundEntry *entry = gSoundEntries;
    int i;

    switch (group) {
    case SOUND_ALL_MUSIC - SOUND_ALL_MUSIC:
        for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
            if (entry->number < 0) {
                continue;
            }
            if (entry->id & SOUND_ID_EFFECT) {
                continue;
            }
            Sound_SetEntryVolume(entry, volume, frames);
        }
        return 1;
    case SOUND_ALL_UNMARKED_EFFECTS - SOUND_ALL_MUSIC:
        for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
            if (entry->number < 0) {
                continue;
            }
            if (!(entry->id & SOUND_ID_EFFECT)) {
                continue;
            }
            if (entry->id & SOUND_ID_MARKED) {
                continue;
            }
            Sound_SetEntryVolume(entry, volume, frames);
        }
        return 1;
    case SOUND_ALL_MARKED_EFFECTS - SOUND_ALL_MUSIC:
        for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
            if (entry->number < 0) {
                continue;
            }
            if (!(entry->id & SOUND_ID_EFFECT)) {
                continue;
            }
            if (!(entry->id & SOUND_ID_MARKED)) {
                continue;
            }
            Sound_SetEntryVolume(entry, volume, frames);
        }
        return 1;
    case SOUND_ALL_EFFECTS - SOUND_ALL_MUSIC:
        for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
            if (entry->number < 0) {
                continue;
            }
            if (!(entry->id & SOUND_ID_EFFECT)) {
                continue;
            }
            Sound_SetEntryVolume(entry, volume, frames);
        }
        return 1;
    case SOUND_ALL - SOUND_ALL_MUSIC:
        for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
            if (entry->number < 0) {
                continue;
            }
            Sound_SetEntryVolume(entry, volume, frames);
        }
        return 1;
    case SOUND_VOLUME_DEF_MARKED_EFFECTS - SOUND_ALL_MUSIC:
        for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
            unsigned int entryId;
            SoundDef *defs;
            if (entry->number < 0) {
                continue;
            }
            entryId = entry->id;
            if (!(entryId & SOUND_ID_EFFECT)) {
                continue;
            }
            defs = gSound.defs;
            if (!(defs[(unsigned short)entryId].flags & SOUND_DEF_MARKED)) {
                continue;
            }
            Sound_SetEntryVolume(entry, volume, frames);
        }
        return 1;
    default: {
        SoundEntry *found = Sound_FindEntry(id);
        if (found == 0) {
            return 0;
        }
        Sound_SetEntryVolume(found, volume, frames);
        return 1;
    }
    }
}
