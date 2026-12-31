#include "../game/sound_state.h"

enum { OTHER_ENTRIES = SOUND_ENTRIES - SOUND_MUSIC_ENTRIES };

/* For a sound of kind 3 or 4: stops an effect of those kinds whose priority value is not above its
 * own. Preferred is one with the only reference to its data, and of those the lowest rangeOrder;
 * otherwise every entry playing the last other candidate is stopped. Never stops `exclude`. */
int Sound_StopEffectsAtOrBelowPriority(unsigned int id, SoundEntry *exclude) {
    int i;
    SoundEntry *best;
    int limit;
    int priority;
    SoundEntry *entry;
    SoundEntry *other;
    int order;
    int kind;
    unsigned int entryId;
    int offset; /* of the definition: computed before the order is read */
    kind = SOUND_ID_KIND(id);
    if (kind != SOUND_KIND_SEQUENCE_ARCHIVE_3 && kind != SOUND_KIND_STREAM) {
        return 0;
    }
    priority = gSound.defs[(unsigned short)id].priority & 0x7f;
    other = 0;
    best = 0;
    entry = &gSoundEntries[SOUND_MUSIC_ENTRIES];
    limit = 0x8000;
    for (i = 0; i < OTHER_ENTRIES; i++, entry++) {
        if (entry->number < 0 || entry == exclude) {
            continue;
        }
        entryId = entry->id;
        if (!(entryId & SOUND_ID_EFFECT)) {
            continue;
        }
        offset = (unsigned short)entryId * sizeof(SoundDef);
        kind = SOUND_ID_KIND(entryId);
        order = entry->rangeOrder;
        if (order < 0 || order >= limit) {
            continue;
        }
        if ((((unsigned char *)gSound.defs)[offset] & 0x7f) > priority) {
            continue;
        }
        if ((unsigned int)(kind - SOUND_KIND_SEQUENCE_ARCHIVE_3) > 1) {
            continue;
        }
        if (entry->load->refCount == 1) {
            limit = order;
            best = entry;
        } else {
            other = entry;
        }
    }
    if (best == 0) {
        if (other == 0) {
            return 0;
        }
        id = other->id;
        entry = &gSoundEntries[SOUND_MUSIC_ENTRIES];
        for (i = 0; i < OTHER_ENTRIES; i++, entry++) {
            if (entry->number >= 0 && entry != exclude && (entry->id & SOUND_ID_EFFECT) &&
                entry->id == id) {
                Sound_StopLinkedEntries(entry, 0);
            }
        }
        return 1;
    }
    Sound_StopLinkedEntries(best, 0);
    return 1;
}
