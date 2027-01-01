#include "game/sequence_player.h"
#include "game/sound_load.h"
#include "game/sound_playback.h"
#include "game/sound_stream.h"
#include "game/sound.h"

extern int Sound_SetVolume(int id, int volume, unsigned short frames);
struct SoundStreamPlayer;
extern void Sound_StopEntryStream(struct SoundStreamPlayer **p, int fadeFrames);

/* Moves the pause or resume of an entry on by one step. Returns 1 while the entry is pausing,
 * paused, resuming or still loading, else 0.
 * PAUSE_FADE_OUT to PAUSE_HELD fade out and pause. On resume, streams restart and sequences
 * may reload waves and unpause. Some kinds jump straight to PAUSE_FADE_IN.
 * A second request can reverse the transition.
 * The Sound_Set... functions take an identifier or, as here, the address of an entry. */
int Sound_UpdatePlaybackState(SoundEntry *entry) {
    int flags = entry->flags;
    int state;
    int kind;

    if (flags & SOUND_STOPPING) {
        return 0;
    }
    if (entry->load->state != SOUND_REQUEST_READY) {
        return 1;
    }
    if (flags & (SOUND_PAUSE_REQUEST | SOUND_RESUME_REQUEST)) {
        entry->nextPauseState = 0;
        if (flags & SOUND_PAUSE_REQUEST) {
            flags &= ~SOUND_PAUSE_REQUEST;
            if (flags & SOUND_PAUSING) {
                if ((entry->pauseState & PAUSE_STEP_MASK) >= PAUSE_RELOAD) {
                    entry->nextPauseState = PAUSE_FADE_OUT;
                }
            } else {
                entry->pauseState = PAUSE_FADE_OUT;
                flags |= SOUND_PAUSING;
            }
        } else {
            flags &= ~SOUND_RESUME_REQUEST;
            if (flags & SOUND_PAUSING) {
                if ((entry->pauseState & PAUSE_STEP_MASK) < PAUSE_RELOAD) {
                    entry->nextPauseState = PAUSE_RELOAD;
                }
            } else {
                entry->pauseState = PAUSE_RELOAD;
                flags |= SOUND_PAUSING;
            }
        }
        entry->flags = flags;
    }
    if (!(flags & SOUND_PAUSING)) {
        return 0;
    }
    flags = entry->flags & ~SOUND_PAUSED;
    state = entry->pauseState;
    if (state == PAUSE_HELD) {
        flags |= SOUND_PAUSED;
    }
    entry->flags = flags;
    if (!(state & PAUSE_STEP_ENTERED) && entry->nextPauseState) {
        state = entry->pauseState = entry->nextPauseState;
        entry->nextPauseState = 0;
    }
    kind = SOUND_ID_KIND(entry->id);
    switch (state & PAUSE_STEP_MASK) {
    case PAUSE_FADE_OUT:
        if (!(state & PAUSE_STEP_ENTERED)) {
            entry->pauseState |= PAUSE_STEP_ENTERED;
            entry->pauseVolume = 0;
            Sound_SetVolume((int)entry, entry->volume, entry->pauseFrames);
        }
        {
            int delay = entry->pauseFrames - 1;
            entry->pauseFrames = delay;
            if (delay + 1 <= 0) {
                Sound_SetPauseState(entry, PAUSE_STOP, PAUSE_FADE_IN);
            }
        }
        break;
    case PAUSE_STOP:
        if (!(state & PAUSE_STEP_ENTERED)) {
            entry->pauseState |= PAUSE_STEP_ENTERED;
        }
        if (kind == SOUND_KIND_STREAM) {
            entry->streamPosition = Sound_GetStreamPosition(entry->stream);
            Sound_StopEntryStream(&entry->stream, 0);
        } else if (!(entry->flags & SOUND_UNK_2) && kind == SOUND_KIND_SEQUENCE) {
            NNS_SndPlayerPause(&entry->sequence, 1);
            Sound_ReleaseOrReloadWaves(entry->load, 0, 1);
        }
        entry->flags |= SOUND_PAUSED;
        Sound_UpdateCurrentMusicSlot();
        Sound_ResumeWaitingMusic();
        Sound_SetPauseState(entry, PAUSE_HELD, PAUSE_RELOAD);
        break;
    case PAUSE_HELD:
        return 1;
    case PAUSE_RELOAD:
        if (!(state & PAUSE_STEP_ENTERED)) {
            if (kind != SOUND_KIND_STREAM) {
                if (kind != SOUND_KIND_SEQUENCE || (entry->flags & SOUND_UNK_2)) {
                    Sound_SetPauseState(entry, PAUSE_FADE_IN, PAUSE_FADE_OUT);
                    break;
                }
                if (entry->load->loadFlags & SOUND_LOAD_UNK_80) {
                    entry->pauseState |= PAUSE_STEP_ENTERED;
                    break;
                }
                if (!Sound_ReleaseOrReloadWaves(entry->load, 0, 0)) {
                    return 1;
                }
                entry->load->unk0 = 0;
                entry->load->state = SOUND_REQUEST_BANK;
            } else {
                Sound_StopEntryStream(&entry->stream, 0);
                entry->handle = 0;
                if (!Sound_CreateStream(&entry->stream, entry->channel, entry->id,
                                        entry->streamPosition)) {
                    return 1;
                }
            }
            entry->pauseState |= PAUSE_STEP_ENTERED;
        } else {
            int ready = 0;
            if (entry->load->state == SOUND_REQUEST_READY) {
                ready = 1;
            }
            if (ready & 1) {
                Sound_SetPauseState(entry, PAUSE_RESTART, PAUSE_STOP);
            }
        }
        break;
    case PAUSE_RESTART:
        if (!(state & PAUSE_STEP_ENTERED)) {
            entry->pauseState |= PAUSE_STEP_ENTERED;
            if (kind == SOUND_KIND_STREAM) {
                if (!Sound_StartStream(entry->stream)) {
                    entry->pauseState &= ~PAUSE_STEP_ENTERED;
                } else {
                    Sound_SetPauseState(entry, PAUSE_FADE_IN, PAUSE_STOP);
                }
            } else {
                NNS_SndPlayerPause(&entry->sequence, 0);
                entry->pauseTimer = 4;
                Sound_SetTempo((int)entry, 0x1000);
            }
        } else {
            if (--entry->pauseTimer == 0) {
                Sound_SetTempo((int)entry, 0x100);
                Sound_SetPauseState(entry, PAUSE_FADE_IN, PAUSE_STOP);
            }
        }
        break;
    case PAUSE_FADE_IN:
        entry->flags &= ~SOUND_HAS_LINK;
        Sound_StopFlaggedMusic(entry->resumeFrames);
        entry->pauseVolume = SOUND_VOLUME_MAX;
        Sound_SetVolume((int)entry, entry->volume, entry->resumeFrames);
        /* Clears SOUND_SUSPENDED and the five pause bits: paused, 2, pausing and both requests. */
        entry->flags &= 0xffffefe0;
        entry->pauseState = 0;
        Sound_UpdateCurrentMusicSlot();
        break;
    }
    return 1;
}
