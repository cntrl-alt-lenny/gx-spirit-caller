#define SOUND_STATE_HEAD_ONLY           /* see SoundStateHead */
#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* Sound_InitEntry  sets the entry up */

extern void Sound_DoNothing(void);

/* Starts music on one of the four channels; returns its entry or null, and notes the outcome in
 * gSound.playResult. If the music is playing already its entry is returned, but not for a negative
 * `id`. */
SoundEntry *Sound_SelectOrCreateMusicEntry(int id, int options, int fadeInFrames, int fadeOutFrames,
    int mode) {
    int originalId;
    int i;
    int activeMask;       /* Low bits track active channels. A freed slot sets a high bit. */
    int lastActive;
    int slot;                   /* the channel to use: a free or a waiting one */
    int activeCount;
    int waitingSlot;                /* a channel whose music is not loaded yet */
    int musicId;
    int retried;
    SoundEntry *selected;

    gSound.playResult = 0;
    if (!(gSound.flags & SOUND_STATE_ENABLED)) {
        return 0;
    }
    if (mode & 0x20) {
        options |= 0x600;
    }
    originalId = id;
    if (id < 0) {
        id = -id;
    }
    id = Sound_NormaliseSoundId(id);
    if (fadeOutFrames < 0) {
        fadeOutFrames = 30;
    }
    if (fadeInFrames < 0) {
        fadeInFrames = 30;
        if (gSound.currentMusic < 0) {
            fadeInFrames = 0;
        }
    }
    Sound_UpdateCurrentMusicSlot();
    musicId = id & ~SOUND_ID_EFFECT;
    retried = 0;
    do {
        waitingSlot = -1;
        activeCount = 0;
        lastActive = waitingSlot;
        slot = waitingSlot;
        activeMask = activeCount;
        for (i = 0; i < SOUND_MUSIC_ENTRIES; i++) {
            SoundEntry *entry = gSound_MusicEntries[i];
            if (!entry) {
                slot = i;
            } else {
                if (entry->id == musicId
                    && !(entry->state
                         & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_STOPPING | SOUND_SUSPENDED
                            | SOUND_WAITING))
                    && originalId >= 0) {
                    gSound.playResult = 0x80;
                    return entry;
                }
                if (entry->state & SOUND_WAITING) {
                    waitingSlot = i;
                } else if (!(entry->state & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_SUSPENDED))) {
                    activeMask |= 1 << i;
                    lastActive = i;
                    activeCount++;
                }
            }
        }
        if (!(mode & 0x20) && waitingSlot >= 0) {
            slot = waitingSlot;
        }
        /* Fade out what is playing, and count again if that freed a channel. */
        if (!retried && activeMask && !(options & 0x800) && !(mode & 0x80)) {
            i = 0;
            while (activeMask & 15) {
                if (activeMask & 1) {
                    Sound_StopLinkedEntries(gSound_MusicEntries[i], fadeOutFrames);
                    if (!gSound_MusicEntries[i]) {
                        activeMask |= 0x8000;
                    }
                }
                i++;
                activeMask >>= 1;
            }
            if (activeMask) {
                retried = 1;
                continue;
            }
        }
        break;
    } while (1);
    if (activeCount >= 2) {
        lastActive = gSound.currentMusic;
    }
    if ((mode & 0x40) && slot >= 0) {
        goto queueMusic;
    }
    if (slot >= 0 && lastActive < 0) {
        goto loadMusic;
    }

selectChannel:
    if (gSound.currentMusic < 0) {
        slot = 0;
    } else {
        if (options & 0x2000) {
            if (slot >= 0) {
                goto loadMusic;
            }
            options &= ~0x2000;
        }
        if (slot < 0) {
            return 0;
        }
    }

queueMusic:
    /* Enter the music without loading it. */
    if (!(mode & 1)) {
        return 0;
    }
    selected = &gSoundEntries[slot];
    Sound_InitEntry(selected, musicId, musicId);
    selected->state = SOUND_WAITING;
    selected->slot = (signed char)slot;
    selected->fadeFrames = fadeInFrames;
    gSound.currentMusic = slot;
    selected->options = options;
    selected->channel = slot;
    selected->number = (signed char)slot;
    gSound_MusicEntries[slot] = selected;
    Sound_DoNothing();
    gSound.playResult = 2;
    return selected;

loadMusic:
    selected = Sound_PreparePlaybackEntry(musicId, slot | 0x8000, fadeInFrames, options);
    if (!selected) {
        if (!(options & 0x800)) {
            if (Sound_IsOtherEntryActive(0)) {
                options &= ~0x2000;
                goto selectChannel;
            }
        }
        return 0;
    }
    gSound.currentMusic = slot;
    gSound_MusicEntries[slot] = selected;
    gSound.playResult = 1;
    return selected;
}
