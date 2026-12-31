#include "../game/sound_load.h"
#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/*
 * Sound_ApplyPlayLimit  nonzero: leave the entry as it is
 * Sound_InitEntry  sets the entry up
 * Sound_GetRandomBelow  picks a variation
 * Sound_LoadData  loads the data
 */

extern void Sound_DoNothing(void);
struct SoundArcBlock;                       /* game/sound.h: a head of 0x20 bytes, then the data */
extern struct SoundArcBlock *Sound_FindArchiveBlock(int id);
struct SoundStreamPlayer;
extern int Sound_CreateStream(struct SoundStreamPlayer **owner, int stream, int id, int arg);

/* gSound.flags read anew at each test. */
#define STATE_FLAGS (*(volatile unsigned short *)&gSound.flags)

/* Loads a sound into an entry; returns the entry or null. A negative `slot` means none. The low 5
 * bits of `options` give the copies allowed; 0 or 1 takes the definition's limit. */
SoundEntry *Sound_PreparePlaybackEntry(int id, int slot, int fadeFrames, int options) {
    unsigned short index;
    int flags = options;
    int soundId = id;
    SoundDef *def;
    int requested;
    SoundEntry *entry;
    int kind;
    int sameSound = 1;          /* the entry is already playing this sound */
    int isEffect;
    int count;
    int limit;
    int number;
    SoundLoadRequest *load;
    int stream;
    struct SoundArcBlock *block;
    if (!(STATE_FLAGS & SOUND_STATE_ENABLED)) {
        return 0;
    }
    if (STATE_FLAGS & SOUND_STATE_SHUTTING_DOWN) {
        return 0;
    }
    if (STATE_FLAGS & SOUND_STATE_UNK_1000) {
        flags |= 0x8080;
    }
    index = (unsigned short)soundId;
    def = &gSound.defs[index];
    requested = index;
    if (soundId & SOUND_ID_EFFECT) {
        for (;;) {
            if ((def->variations >> 5) < 2) {
                break;
            }
            soundId = Sound_NormaliseSoundId(index + Sound_GetRandomBelow(def->variations >> 5)) | SOUND_ID_EFFECT;
            index = (unsigned short)soundId;
            def = &gSound.defs[index];
            if (requested == index) {
                break;
            }
        }
    }
    kind = SOUND_ID_KIND((unsigned int)soundId);
    isEffect = soundId & SOUND_ID_EFFECT;
    if (!isEffect) {
        if (slot >= 0) {
            /* Music takes a slot only from 0x8000 up (Sound_SelectOrCreateMusicEntry adds that);
             * the low four bits count. */
            if (slot < 0x8000) {
                return 0;
            }
            slot &= 15;
        }
        if (kind == SOUND_KIND_STREAM) {
            slot = -1;
        }
    }
    limit = (def->limit & 15) + 1;
    count = flags & 31;
    if (!count) {
        count = 1;
    }
    if (count == 1) {
        if (limit > count) {
            count = limit;
            flags = (flags & ~31) | limit;
        }
    }
    number = Sound_ChooseEntryIndex(soundId, requested, slot, count, flags & 0x1000);
    if (number < 0) {
        return 0;
    }
    if (!Sound_CanReplaceEntry(soundId, number)) {
        return 0;
    }
    entry = &gSoundEntries[number];
    if (Sound_ApplyPlayLimit(entry, soundId)) {
        return 0;
    }
    if (kind != SOUND_KIND_STREAM && entry->id == soundId && !(entry->state & SOUND_WAITING)) {
    } else {
        sameSound = 0;
        if (!(entry->state & SOUND_WAITING)) {
            Sound_StopLinkedEntries(entry, sameSound);
        }
    }
    if (isEffect && entry->requestedIndex == requested && entry->holdFrames != 0) {
        if (entry->holdFrames - gSound.pendingFrames > 0) {
            return 0;
        }
    }
    switch (kind) {
    case SOUND_KIND_SEQUENCE:
        load = Sound_LoadData(soundId, flags);
        if (load) {
            Sound_InitEntry(entry,soundId,requested);
            if (number < SOUND_MUSIC_ENTRIES) {
                Sound_ResetTrackVolumes(number);
            }
            entry->load = load;
            entry->slot = slot;
            entry->fadeFrames = fadeFrames;
            entry->number = number;
        } else {
            return 0;
        }
        break;
    case SOUND_KIND_SEQUENCE_ARCHIVE:
        load = Sound_LoadData(soundId, flags);
        if (load) {
            Sound_InitEntry(entry,soundId,requested);
            entry->load = load;
            entry->slot = slot;
            entry->fadeFrames = fadeFrames;
            entry->number = number;
            sameSound = 0;
        } else {
            Sound_StopLinkedEntries(entry,0);
            return 0;
        }
        break;
    case SOUND_KIND_SEQUENCE_ARCHIVE_3:
        for (;;) {
            load = Sound_LoadData(soundId, flags);
            if (load) {
                break;
            }
            if (!Sound_StopEffectsAtOrBelowPriority(soundId,entry)) {
                return 0;
            }
        }
        Sound_InitEntry(entry,soundId,requested);
        entry->load = load;
        entry->slot = slot;
        entry->fadeFrames = fadeFrames;
        entry->number = number;
        break;
    case SOUND_KIND_STREAM:
        stream = number - SOUND_FIRST_STREAM_ENTRY;
        load = Sound_LoadSoundData(soundId, flags, stream);
        if (!load) {
            return 0;
        }
        Sound_InitEntry(entry,soundId,requested);
        entry->load = load;
        entry->slot = slot;
        entry->fadeFrames = fadeFrames;
        entry->channel = stream;
        entry->number = number;
        entry->handle = 0;
        for (;;) {
            if (Sound_CreateStream(&entry->stream,stream,soundId,0)) {
                break;
            }
            if (!(entry->id & SOUND_ID_EFFECT) || !Sound_StopEffectsAtOrBelowPriority(soundId,entry)) {
                Sound_StopLinkedEntries(entry,0);
                return 0;
            }
        }
        break;
    case 0: case SOUND_KIND_WAVE: default: return 0;
    }
    entry->options = flags;
    entry->holdFrames = (def->flags & 15) * 2;
    if (sameSound) {
        Sound_ReleaseEntryData(entry);
    }
    Sound_UpdateEntryOrder(entry,0);
    if (Sound_GetVowSizeOrOffset(soundId,1) > 0) {
        block = Sound_FindArchiveBlock(index | 0x8c00000);
        if (block) {
            entry->vowData = (unsigned char *)block+0x20;
        }
    }
    Sound_DoNothing();
    return entry;
}
