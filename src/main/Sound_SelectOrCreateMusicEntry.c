#define SOUND_STATE_HEAD_ONLY           /* see SoundStateHead */
#include "game/sound_playback.h"
#include "game/sound_state.h"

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
    if (mode & SOUND_MODE_NEW_CHANNEL) {
        options |= SOUND_LOAD_PRIORITY | SOUND_LOAD_PRIORITY_LOW;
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
                    && !(entry->flags
                         & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_STOPPING | SOUND_SUSPENDED
                            | SOUND_WAITING))
                    && originalId >= 0) {
                    gSound.playResult = SOUND_PLAY_ALREADY;
                    return entry;
                }
                if (entry->flags & SOUND_WAITING) {
                    waitingSlot = i;
                } else if (!(entry->flags & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_SUSPENDED))) {
                    activeMask |= 1 << i;
                    lastActive = i;
                    activeCount++;
                }
            }
        }
        if (!(mode & SOUND_MODE_NEW_CHANNEL) && waitingSlot >= 0) {
            slot = waitingSlot;
        }
        /* Fade out what is playing, and count again if that freed a channel. */
        if (!retried && activeMask && !(options & SOUND_OPTION_KEEP_PLAYING)
            && !(mode & SOUND_MODE_KEEP_PLAYING)) {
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
    if ((mode & SOUND_MODE_QUEUE) && slot >= 0) {
        goto queueMusic;
    }
    if (slot >= 0 && lastActive < 0) {
        goto loadMusic;
    }

selectChannel:
    if (gSound.currentMusic < 0) {
        slot = 0;
    } else {
        if (options & SOUND_OPTION_LOAD_FIRST) {
            if (slot >= 0) {
                goto loadMusic;
            }
            options &= ~SOUND_OPTION_LOAD_FIRST;
        }
        if (slot < 0) {
            return 0;
        }
    }

queueMusic:
    /* Enter the music without loading it. */
    if (!(mode & SOUND_MODE_MAY_QUEUE)) {
        return 0;
    }
    selected = &gSoundEntries[slot];
    Sound_InitEntry(selected, musicId, musicId);
    selected->flags = SOUND_WAITING;
    selected->slot = (signed char)slot;
    selected->fadeFrames = fadeInFrames;
    gSound.currentMusic = slot;
    selected->options = options;
    selected->channel = slot;
    selected->number = (signed char)slot;
    gSound_MusicEntries[slot] = selected;
    Sound_DoNothing();
    gSound.playResult = SOUND_PLAY_QUEUED;
    return selected;

loadMusic:
    selected = Sound_PreparePlaybackEntry(musicId, slot | SOUND_MUSIC_SLOT, fadeInFrames, options);
    if (!selected) {
        if (!(options & SOUND_OPTION_KEEP_PLAYING)) {
            if (Sound_IsOtherEntryActive(0)) {
                options &= ~SOUND_OPTION_LOAD_FIRST;
                goto selectChannel;
            }
        }
        return 0;
    }
    gSound.currentMusic = slot;
    gSound_MusicEntries[slot] = selected;
    gSound.playResult = SOUND_PLAY_LOADED;
    return selected;
}
