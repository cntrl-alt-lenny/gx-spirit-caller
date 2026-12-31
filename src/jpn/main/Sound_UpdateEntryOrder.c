#include "../game/sound_state.h"

void Sound_UpdateEntryOrder(SoundEntry *p, int clear) {
    SoundEntry *entry;
    int i;
    int count;
    int old;
    int end;
    unsigned int id;
    int j;
    int old2;
    int count2;
    SoundEntry *entry2;
    if (p == 0) {
        return;
    }
    if (p->number >= SOUND_MUSIC_ENTRIES) {
        if (p->number >= SOUND_FIRST_STREAM_ENTRY) {
            i = SOUND_FIRST_STREAM_ENTRY;
            end = SOUND_ENTRIES;
        } else {
            i = SOUND_MUSIC_ENTRIES;
            end = SOUND_FIRST_STREAM_ENTRY;
        }
    } else {
        i = 0;
        end = SOUND_MUSIC_ENTRIES;
    }
    entry = &gSoundEntries[i];
    old = p->rangeOrder;
    count = 0;
    if (old < 0) {
        old = 0xff;
    }
    do {
        if (entry->number >= 0 && !(entry->state & SOUND_WAITING)) {
            count++;
            if (entry->rangeOrder >= old) {
                --entry->rangeOrder;
            }
        }
        i++;
        entry++;
    } while (i < end);
    p->rangeOrder = count;
    old2 = p->sameOrder;
    id = p->id;
    entry2 = gSoundEntries;
    if (old2 < 0) {
        old2 = 0xff;
    }
    j = count2 = 0;
    for (; j < SOUND_ENTRIES; j++, entry2++) {
        if (entry2->number >= 0 && entry2->id == id) {
            count2++;
            if (entry2->sameOrder >= old2) {
                --entry2->sameOrder;
            }
        }
    }
    p->sameOrder = count2;
    if (clear) {
        p->rangeOrder = -1;
        p->sameOrder = p->rangeOrder;
    }
}
