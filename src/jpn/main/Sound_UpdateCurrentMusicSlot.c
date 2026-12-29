#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* A stopping linked entry yields only to an eligible unlinked entry.
 * A lone entry is the fallback even when paused or waiting. */
int Sound_UpdateCurrentMusicSlot(void) {
    int newestOrder;
    int linked;
    int count;

    count = 0;
    linked = -1;
    newestOrder = -1;
    int selected = -1;
    int last = -1;
    int i;

    for (i = 0; i < SOUND_MUSIC_ENTRIES; i++) {
        SoundEntry *entry = gSound_MusicEntries[i];

        if (entry == 0) {
            continue;
        }
        if (entry->number < 0) {
            gSound_MusicEntries[i] = 0;
            continue;
        }
        last = i;
        count++;
        if (entry->flags & SOUND_IS_LINK) {
            linked = i;
            if (entry->flags & SOUND_STOPPING) {
                linked |= 0x80;
            }
        } else if (!(entry->flags &
                     (SOUND_SUSPENDED | SOUND_WAITING | SOUND_UNK_2 | SOUND_PAUSED))) {
            if (selected < 0 || entry->rangeOrder > newestOrder) {
                newestOrder = entry->rangeOrder;
                selected = i;
            }
        }
    }
    if (linked >= 0 && (selected < 0 || !(linked & 0x80))) {
        selected = linked & 0xf;
    }
    if (selected < 0 && count == 1) {
        selected = last;
    }
    gSound.currentMusic = selected;
    return selected;
}



