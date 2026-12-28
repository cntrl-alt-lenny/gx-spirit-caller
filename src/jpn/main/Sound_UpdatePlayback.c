/* Step each category ramp once. Elapsed counters advance by one to four frames.
 * When commands pile up, defer individual entries before streams. */
#include "game/types.h"
#include <nitro/os_sync.h>

#include "../game/sound_ramp.h"
#include "../game/sound_state.h"
typedef struct {
    u16 activeMask, unused;
    SoundShortRamp track[16];
} TrackFades;
struct SoundStreamPlayer;
struct SndHandle;                   /* game/library_objects.h: the handle of an entry */
struct Obj;
/* The original reaches the listener flags from the start of gSound. */
typedef struct {
    SoundState sound;
    char pad64[0xd4 - sizeof(SoundState)];
    SoundListener listener;
} PlaybackState;
extern TrackFades gSoundTrackFades[];
extern struct OSThread gSoundLoaderThread;
extern int Sound_ApplyPlayLimit(struct SoundEntry *self, int idArg);
extern int Sound_UpdatePlaybackState(SoundEntry *entry);
extern void Sound_SpeedUpAsValueFalls(SoundEntry *o);
extern void Sound_StopAndRestore(struct SoundEntry *entry, int frames);
extern int Sound_IsOtherEntryActive(struct SoundEntry *self);
extern int Sound_GetPendingWork(void);
extern void Sound_FadeGlobalVolume(int index, int target, u16 frames);
extern int Sound_SetPan(int id, int pan, u16 frames);
/* The definition takes unsigned short frames; declared so, the ramp's count is loaded unsigned here
 * and the bytes differ. */
extern int Sound_SetPitch(int id, int target, int frames, int relative);
extern int Sound_SetTempo(int id, int v);
extern int Sound_SetTrackParam26(int a, int b);
extern int Sound_SetTrackParam25(int a, int b);
extern int Sound_StepLinearRamp(SoundRamp *a);
extern int Sound_StepTrackFade(SoundShortRamp *a);
extern int Sound_FadeChannelVolume(int id, u32 trackIndexOrMask, int volume, u16 frames);
extern void Sound_UpdateStreams(void);
extern int Sound_StartStream(struct SoundStreamPlayer *player);
extern int Sound_IsStreamReady(struct SoundStreamPlayer *player);
extern int Sound_IsStreamMissingOrEnded(struct SoundStreamPlayer *player);
extern void NNS_SndMain(void);
extern int NNS_SndWaveOutIsPlaying(struct Obj *output);
extern void NNS_SndWaveOutSetVolume(WaveChannel *self, int arg);
extern void Snd_SetHandleTrackVolume(struct SndHandle *handle, int tracks, int volume);
extern int NNS_SndArcPlayerStartSeqArcEx(SndHandle *handle, int playerGroup, int bankNo, int priority,
        int seqArcNo, int index);
extern int NNS_SndArcPlayerStartSeqEx(SndHandle *handle, int playerGroup, int bankNo, int priority,
    int seqNo);
extern int Snd_CountUnsentCommands(void);

/* The original loads the index twice in a row. The compiler does that when only one of the two goes
 * through a pointer to const, and merges them otherwise. */
static inline u16 getIndex(const SoundEntry *p) { return p->vowPos; }

void Sound_UpdatePlayback(void) {
    int i, n;
    int changed;
    SoundEntry *entry = gSoundEntries;

    if (gSound.flags & SOUND_STATE_RUNNING) {
        i = gSound.pendingFrames;
        if (i == 0) {
            i = 1;
        }
        if (i > 4) {
            i = 4;
        }
        gSound.pendingFrames = i;
        changed = 0;
        for (i = 0; i < 3; i++) {
            if (Sound_StepLinearRamp(&gSoundCategoryVolumes[i].ramp)) {
                changed = 1;
            }
        }
        if (Snd_CountUnsentCommands() < 0xdc) {
            Sound_UpdateStreams();
            if (Snd_CountUnsentCommands() < 0xc0) {
                for (n = 0; n < SOUND_ENTRIES; n++, entry++) {
                    int kind;
                    SoundDef *definition;
                    u16 *speed;   /* A pointer: the original copies the tested value for the call */

                    if (entry->number < 0) {
                        continue;
                    }
                    if ((((PlaybackState *)&gSound)->listener.flags & 0x80) && (entry->spatial & 0x80)) {
                        Sound_UpdateSpatialSound(entry);
                    }
                    if (entry->holdFrames != 0) {
                        entry->holdFrames -= gSound.pendingFrames;
                    }
                    kind = SOUND_ID_KIND(entry->id);
                    if (entry->load && entry->load->state != 1) {
                        if (entry->load->state == 4) {
                            entry->load->state = 3;
                            if (entry->id & SOUND_ID_EFFECT) {
                                if (!Sound_StopEffectsAtOrBelowPriority(entry->id, entry)) {
                                    Sound_StopAndRestore(entry, 0);
                                }
                            } else if (!Sound_IsOtherEntryActive(entry)) {
                                entry->load->retries--;
                                if (entry->load->retries <= 0) {
                                    Sound_StopAndRestore(entry, 0);
                                }
                            }
                        }
                        continue;
                    }
                    if (entry->flags & SOUND_STARTING) {
                        if (kind == SOUND_KIND_STREAM && !Sound_IsStreamReady(entry->handle)) {
                            continue;
                        }
                        entry->flags &= ~SOUND_STARTING;
                        if (entry->flags & 0x800) {
                            continue;
                        }
                        definition = &gSound.defs[(u16)entry->id];
                        Sound_ApplyPlayLimit(entry, 0);
                        if (entry->number < 0) {
                            continue;
                        }
                        /* The jumps to setup and apply: the original has each block once. */
                        switch (kind) {
                        case SOUND_KIND_SEQUENCE_ARCHIVE:
                        case SOUND_KIND_SEQUENCE_ARCHIVE_3:
                            if (!NNS_SndArcPlayerStartSeqArcEx(&entry->sequence, entry->number, -1, -1,
                                    definition->number, definition->param)) {
                                continue;
                            }
                            goto setup;
                        case SOUND_KIND_SEQUENCE:
                            if (!NNS_SndArcPlayerStartSeqEx(&entry->sequence, entry->number, -1,
                                    definition->priority & 0x7f, definition->number)) {
                                continue;
                            }
                            if (entry->number < SOUND_MUSIC_ENTRIES) {
                                TrackFades *group = &gSoundTrackFades[entry->number];
                                int trackIndex;
                                for (trackIndex = 0; trackIndex < 16; trackIndex++) {
                                    int value = group->track[trackIndex].current >> 8;
                                    if (value != 127) {
                                        Sound_FadeChannelVolume((int)entry, trackIndex, value, 0);
                                    }
                                }
                            }
setup:
                            if (entry->pitch) {
                                Sound_SetPitch((int)entry, entry->pitch, entry->pitchRamp.frames, 0);
                            }
                            speed = &entry->speed;
                            if (entry->speed) {
                                Sound_SetTempo((int)entry, *speed);
                            }
                            if (entry->trackParam26) {
                                Sound_SetTrackParam26((int)entry, entry->trackParam26);
                            }
                            if (entry->trackParam25) {
                                Sound_SetTrackParam25((int)entry, entry->trackParam25);
                            }
apply:
                            Sound_SetVolume((int)entry, entry->volume, entry->fadeFrames);
                            if (entry->pan != 0x40) {
                                Sound_SetPan((int)entry, entry->pan, 0);
                            }
                            if ((entry->flags & SOUND_HAS_LINK) && entry->link) {
                                if (entry->link->link == entry) {
                                    entry->link->link = 0;
                                    Sound_StopLinkedEntries(entry->link, entry->fadeFrames);
                                }
                                entry->link = 0;
                                entry->flags &= ~SOUND_HAS_LINK;
                            }
                            break;
                        case SOUND_KIND_STREAM:
                            if (!Sound_StartStream(entry->handle)) {
                                Sound_StopLinkedEntries(entry, 0);
                                continue;
                            }
                            goto apply;
                        }
                        if (definition->kind >> 4) {
                            int value = (15 - (definition->kind >> 4)) * 127 >> 4;
                            gSound.duckCount++;
                            Sound_FadeGlobalVolume(0, value, 8);
                        }
                        continue;
                    }
                    if (entry->flags & (SOUND_WAITING | 0x800)) {
                        continue;
                    }
                    if (kind == SOUND_KIND_WAVE && Sound_StepLinearRamp(&entry->waveVolume)) {
                        NNS_SndWaveOutSetVolume(entry->handle, entry->waveVolume.current >> 8);
                        if (entry->waveVolume.current == 0 && (entry->flags & SOUND_STOPPING)) {
                            Sound_StopAndRestore(entry, 0);
                            continue;
                        }
                    }
                    if (n < SOUND_MUSIC_ENTRIES && gSoundTrackFades[n].activeMask) {
                        SoundShortRamp *trackRamp = gSoundTrackFades[n].track;
                        int bit = 1;
                        int mask = gSoundTrackFades[n].activeMask;
                        while (mask) {
                            if (mask & 1) {
                                if (!Sound_StepTrackFade(trackRamp)) {
                                    gSoundTrackFades[n].activeMask &= ~bit;
                                }
                                Snd_SetHandleTrackVolume(&entry->sequence, (u16)bit,
                                    trackRamp->current >> 8);
                            }
                            bit <<= 1;
                            trackRamp++;
                            mask >>= 1;
                        }
                    }
                    if (Sound_UpdatePlaybackState(entry)) {
                        continue;
                    }
                    if (entry->number < 0) {
                        continue;
                    }
                    if (Sound_StepLinearRamp(&entry->pitchRamp)) {
                        Sound_SetPitch((int)entry, (short)(entry->pitchRamp.current >> 8), 0, 0);
                    }
                    if (changed & 1) {
                        Sound_SetVolume((int)entry, entry->volume, 0);
                    }
                    if (entry->isWatched) {
                        Sound_SpeedUpAsValueFalls(entry);
                    }
                    if (!(entry->flags & SOUND_PAUSED) && entry->vowData && entry->vowPos) {
                        u8 *vow = entry->vowData + getIndex(entry);
                        int elapsed = entry->vowElapsed + gSound.pendingFrames;
                        while (1) {
                            int sample = *vow;
                            if (sample == 255) {
                                entry->vowValue = 0;
                                entry->vowPos = 0;
                                break;
                            }
                            entry->vowValue = sample & 7;
                            if (elapsed < (sample >> 3)) {
                                break;
                            }
                            elapsed -= sample >> 3;
                            /* The original writes zero again for a zero value. */
                            if (entry->vowValue != 7) {
                                entry->vowValue = entry->vowValue ? entry->vowValue | 0x80 : entry->vowValue;
                            }
                            entry->vowPos++;
                            vow++;
                        }
                        entry->vowElapsed = elapsed;
                    }
                    if (kind == SOUND_KIND_STREAM) {
                        if (!(entry->flags & SOUND_PAUSED) && Sound_IsStreamMissingOrEnded(entry->handle)) {
                            Sound_StopAndRestore(entry, -1);
                        }
                    } else if (kind == SOUND_KIND_WAVE) {
                        if (!NNS_SndWaveOutIsPlaying(entry->handle)) {
                            Sound_StopAndRestore(entry, -1);
                        }
                    } else if (!entry->handle) {
                        Sound_StopAndRestore(entry, -1);
                    }
                }
                if ((gSound.flags & SOUND_STATE_UNK_8) && Sound_GetPendingWork()) {
                    OS_WakeupThreadDirect(&gSoundLoaderThread);
                }
                if ((gSound.flags & SOUND_STATE_SHUTTING_DOWN) && !Sound_IsOtherEntryActive(0)) {
                    Sound_Shutdown();
                }
            }
        }
        NNS_SndMain();
    }
    gSound.pendingFrames = 0;
}
