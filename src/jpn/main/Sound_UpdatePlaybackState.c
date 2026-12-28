#include "../game/sound.h"

typedef unsigned char u8;
extern void Sound_SetPauseState(SoundEntry *p, u8 b, u8 c);
extern void Sound_ResumeWaitingMusic(void);
extern void Sound_StopFlaggedMusic(int a);
extern int Sound_UpdateCurrentMusicSlot(void);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);
extern int Sound_SetTempo(int id, int v);
extern int Sound_ReleaseOrReloadWaves(SoundLoadRequest *request, int flags, int release);
struct SoundStreamPlayer;
extern int Sound_CreateStream(struct SoundStreamPlayer **owner, int index, int id, int arg);
extern int Sound_StartStream(SoundStreamPlayer *player);
extern void Sound_StopEntryStream(struct SoundStreamPlayer **p, int fadeFrames);
extern int Sound_GetStreamPosition(SoundStreamPlayer *ctx);
extern void NNS_SndPlayerPause(void *handle, int paused);

/* Steps 1 to 3 fade out and pause. On resume, streams restart and sequences
 * may reload waves and unpause. Some kinds jump straight to step 6.
 * Bit 7 marks a step already entered. A second request can reverse the transition. */
int Sound_UpdatePlaybackState(SoundEntry *entry) {
    int flags = entry->flags;
    int state;
    int kind;

    if (flags & SOUND_ENTRY_STOPPING) {
        return 0;
    }
    if (entry->load->state != SOUND_REQUEST_READY) {
        return 1;
    }
    if (flags & (SOUND_ENTRY_PAUSE_REQUEST | SOUND_ENTRY_RESUME_REQUEST)) {
        entry->nextPauseState = 0;
        if (flags & SOUND_ENTRY_PAUSE_REQUEST) {
            flags &= ~SOUND_ENTRY_PAUSE_REQUEST;
            if (flags & SOUND_ENTRY_PAUSING) {
                if ((entry->pauseState & 15) >= 4) {
                    entry->nextPauseState = 1;
                }
            } else {
                entry->pauseState = 1;
                flags |= SOUND_ENTRY_PAUSING;
            }
        } else {
            flags &= ~SOUND_ENTRY_RESUME_REQUEST;
            if (flags & SOUND_ENTRY_PAUSING) {
                if ((entry->pauseState & 15) < 4) {
                    entry->nextPauseState = 4;
                }
            } else {
                entry->pauseState = 4;
                flags |= SOUND_ENTRY_PAUSING;
            }
        }
        entry->flags = flags;
    }
    if (!(flags & SOUND_ENTRY_PAUSING)) {
        return 0;
    }
    flags = entry->flags & ~SOUND_ENTRY_PAUSED;
    state = entry->pauseState;
    if (state == 3) {
        flags |= SOUND_ENTRY_PAUSED;
    }
    entry->flags = flags;
    if (!(state & 0x80) && entry->nextPauseState) {
        state = entry->pauseState = entry->nextPauseState;
        entry->nextPauseState = 0;
    }
    kind = SOUND_ID_KIND(entry->id);
    switch (state & 15) {
    case 1:
        if (!(state & 0x80)) {
            entry->pauseState |= 0x80;
            entry->pauseVolume = 0;
            Sound_SetVolume((int)entry, entry->volume, entry->pauseFrames);
        }
        {
            int delay = entry->pauseFrames - 1;
            entry->pauseFrames = delay;
            if (delay + 1 <= 0) {
                Sound_SetPauseState(entry, 2, 6);
            }
        }
        break;
    case 2:
        if (!(state & 0x80)) {
            entry->pauseState |= 0x80;
        }
        if (kind == SOUND_KIND_STREAM) {
            entry->streamPosition = Sound_GetStreamPosition(entry->stream);
            Sound_StopEntryStream(&entry->stream, 0);
        } else if (!(entry->flags & 2) && kind == SOUND_KIND_SEQ) {
            NNS_SndPlayerPause(&entry->sequence, 1);
            Sound_ReleaseOrReloadWaves(entry->load, 0, 1);
        }
        entry->flags |= SOUND_ENTRY_PAUSED;
        Sound_UpdateCurrentMusicSlot();
        Sound_ResumeWaitingMusic();
        Sound_SetPauseState(entry, 3, 4);
        break;
    case 3:
        return 1;
    case 4:
        if (!(state & 0x80)) {
            if (kind != SOUND_KIND_STREAM) {
                if (kind != SOUND_KIND_SEQ || (entry->flags & 2)) {
                    Sound_SetPauseState(entry, 6, 1);
                    break;
                }
                if (entry->load->loadFlags & 0x80) {
                    entry->pauseState |= 0x80;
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
            entry->pauseState |= 0x80;
        } else {
            int ready = 0;
            if (entry->load->state == SOUND_REQUEST_READY) {
                ready = 1;
            }
            if (ready & 1) {
                Sound_SetPauseState(entry, 5, 2);
            }
        }
        break;
    case 5:
        if (!(state & 0x80)) {
            entry->pauseState |= 0x80;
            if (kind == SOUND_KIND_STREAM) {
                if (!Sound_StartStream(entry->stream)) {
                    entry->pauseState &= ~0x80;
                } else {
                    Sound_SetPauseState(entry, 6, 2);
                }
            } else {
                NNS_SndPlayerPause(&entry->sequence, 0);
                entry->pauseTimer = 4;
                Sound_SetTempo((int)entry, 0x1000);
            }
        } else {
            if (--entry->pauseTimer == 0) {
                Sound_SetTempo((int)entry, 0x100);
                Sound_SetPauseState(entry, 6, 2);
            }
        }
        break;
    case 6:
        entry->flags &= ~0x100;
        Sound_StopFlaggedMusic(entry->resumeFrames);
        entry->pauseVolume = 0x7f;
        Sound_SetVolume((int)entry, entry->volume, entry->resumeFrames);
        entry->flags &= 0xffffefe0;
        entry->pauseState = 0;
        Sound_UpdateCurrentMusicSlot();
        break;
    }
    return 1;
}

