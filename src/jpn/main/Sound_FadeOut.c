#include "../game/sound_state.h"

/* Stops an entry, and its link if frames >= 0. */
extern void Sound_StopAndRestore(struct SoundEntry *entry, int frames);
extern void Sound_FadeOutEntryCallback(void *entry, int frames);
/* Calls `callback` on every playing entry whose own or requested index is that of `id`; `id` can
 * also be the address of an entry with that index. */
extern int Sound_VisitEntriesById(unsigned int id, void (*callback)(void *, int), int frames);

/* Fades out every playing copy of a sound, or each playing sound of a group (SOUND_ALL_...).
 * "Unkept" effects are those without SOUND_DEF_KEPT. */
int Sound_FadeOut(unsigned int id, int frames) {
    int duration = frames;
    SoundEntry *entry;
    int i;
    unsigned int mask;
    unsigned int skipKept;
    int wanted;                 /* the effect and mark bits wanted, or -1 for any */
    unsigned int bits;
    unsigned int entryId;

    if (id < SOUND_ALL_MUSIC || id > SOUND_ALL_MUSIC + 0xf) {
        return Sound_VisitEntriesById(id, Sound_FadeOutEntryCallback, duration);
    }
    mask = 0;
    skipKept = 0;
    switch (id) {
    case SOUND_ALL_MUSIC:
        wanted = 0;
        break;
    case SOUND_ALL_UNMARKED_EFFECTS:
        wanted = SOUND_ID_EFFECT;
        break;
    case SOUND_ALL_UNKEPT_EFFECTS:
        skipKept = 1;
    case SOUND_ALL_EFFECTS:
        mask = SOUND_ID_EFFECT;
    case SOUND_ALL_MARKED_EFFECTS:
        wanted = SOUND_ID_EFFECT | SOUND_ID_MARKED;
        break;
    case SOUND_ALL:
        wanted = -1;
        break;
    default:
        return 0;
    }
    entry = gSoundEntries;
    for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
        if (entry->number < 0) {
            continue;
        }
        entryId = entry->id;
        bits = entryId & (SOUND_ID_EFFECT | SOUND_ID_MARKED);
        if (wanted >= 0 && bits != wanted && !(bits & mask)) {
            continue;
        }
        if (skipKept && (gSound.defs[(unsigned short)entryId].flags & SOUND_DEF_KEPT)) {
            continue;
        }
        Sound_StopAndRestore(entry, duration);
    }
    return 1;
}
