#include "../game/sound_capture.h"
#include "../game/sound_state.h"

/* gSound.defs read through its address: the plain member swaps two stack slots. */
#define DEFS (*(SoundDef **)&gSound.defs)

/* Picks the entry for a new sound among the music, effect or stream entries. A copy is a sound in
 * the same slot with the same identifier, requested index or exclusive group. At `limit` sounds, or
 * with no free entry, the copy with the lowest sameOrder is taken over; else a free entry, and with
 * neither the oldest effect in the range. With slot >= 0 every sound in the slot counts towards the
 * limit, not only copies, and a limit of 1 gives entry `slot` of the range at once. Paused,
 * suspended, waiting and SOUND_UNK_2 entries are not counted and not taken over as copies. */
int Sound_ChooseEntryIndex(unsigned int id, int index, int slot, unsigned int limit, int isEffect) {
    SoundEntry *entry, *best;
    int start;
    unsigned int count;
    int sameGroup;
    int result;
    int i, end, group;
    group = gSound.defs[(unsigned short)id].group & 31;
    if (SOUND_ID_KIND(id) != SOUND_KIND_STREAM) {
        if (!isEffect) {
            i = 0;
            end = SOUND_MUSIC_ENTRIES;
        } else {
            i = SOUND_MUSIC_ENTRIES;
            end = SOUND_FIRST_STREAM_ENTRY;
        }
    } else {
        if (slot >= 0) {
            slot &= 7;
        }
        i = SOUND_FIRST_STREAM_ENTRY;
        end = SOUND_ENTRIES;
        /* While the capture runs, the search leaves the last stream entry out. */
        if (Snd_IsCaptureActive()) {
            end--;
        }
    }
    entry = &gSoundEntries[i];
    best = 0;
    start = i;
    count = 0;
    sameGroup = 0;
    result = -1;
    if (slot >= 0) {
        if (limit == 1) {
            return i + slot;
        }
        for (; i < end; i++, entry++) {
            if (entry->number >= 0) {
                unsigned int other = entry->id;
                SoundDef *def = &DEFS[(unsigned short)other];
                if (entry->slot != slot) {
                    continue;
                }
                if (entry->state & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_SUSPENDED | SOUND_WAITING)) {
                    continue;
                }
                count++;
                if (group) {
                    sameGroup = group == (def->group & 31);
                }
                if (!sameGroup && other != id && entry->requestedIndex != index) {
                    continue;
                }
                if (!best || entry->sameOrder < best->sameOrder) {
                    best = entry;
                }
            } else {
                result = i;
            }
        }
    } else {
        for (; i < end; i++, entry++) {
            if (entry->number >= 0) {
                unsigned int other;
                SoundDef *def;
                if (isEffect && !(entry->id & SOUND_ID_EFFECT)) {
                    continue;
                }
                if (!isEffect && (entry->id & SOUND_ID_EFFECT)) {
                    continue;
                }
                other = entry->id;
                def = &DEFS[(unsigned short)other];
                if (group) {
                    sameGroup = group == (def->group & 31);
                }
                if (entry->slot != slot) {
                    continue;
                }
                if (!sameGroup && other != id && entry->requestedIndex != index) {
                    continue;
                }
                if (entry->state & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_SUSPENDED | SOUND_WAITING)) {
                    continue;
                }
                count++;
                if (!best || entry->sameOrder < best->sameOrder) {
                    best = entry;
                }
            } else {
                result = i;
            }
        }
    }
    if (count >= limit || (result < 0 && best)) {
        result = best->number;
    }
    if (result >= 0) {
        return result;
    }
    entry = &gSoundEntries[start];
    {
        int oldest = 255;
        if (start < end) {
            for (; start < end; start++, entry++) {
                if (entry->number < 0) {
                    continue;
                }
                if (entry->rangeOrder < oldest && (entry->id & SOUND_ID_EFFECT)) {
                    oldest = entry->rangeOrder;
                    result = start;
                }
            }
        }
    }
    return result;
}
