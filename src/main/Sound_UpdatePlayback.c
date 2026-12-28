/* Sound_UpdatePlayback: one step of the sound. Takes 1 to 4 as the number of ticks gone by, steps the
 * three volume fades that apply to all, then walks the 28 sound slots: it starts those that wait
 * (flag 0x4000), and for those that play it steps the fades and the command stream, and releases
 * them when they are done. */
#include "game/types.h"
#include <nitro/os_sync.h>

typedef struct { int current, target; short step, frames; } Anim;
typedef struct { short current, target, step, frames; } ShortAnim;
typedef struct { u16 active, unused; ShortAnim ch[16]; } Group;
typedef struct { u8 kind, flags; u16 id; u8 pad4[2]; u8 param; u8 pad7[5]; } Def;
typedef struct { char pad[0x56]; signed char retries; char pad57; u8 state; } Context;
/* SoundEntry of game/sound_state.h, in this file's own view: active (isWatched there) is read as a
 * signed byte here. */
typedef struct SoundEntry Obj;
struct SoundEntry {
    Context *ctx;
    void *handle;
    u8 *stream;
    Anim pitch;
    short base;
    u16 speed, fade;
    u16 index;
    signed char elapsed;
    u8 command;
    char pad22[2];
    signed char pan;
    char pad25;
    signed char volume;
    char pad27[2];
    u8 a, b;
    signed char delay;
    char pad2c[8];
    u32 id;
    char pad38[8];
    Anim anim;
    char pad4c[12];
    u16 spatial;
    char pad5a[2];
    Obj *link;
    char pad60[8];
    u16 flags;
    signed char slot;
    char pad6b[8];
    signed char active;
    char pad74[4];
};
typedef struct {
    char pad0[6];
    u16 tick;
    short count;
    char pada[8];
    u16 flags;
    char pad14[0x20];
    Def *defs;
    char pad38[0xb7];
    u8 spatial;
} Global;
typedef struct { Anim anim; int pad; } GlobalAnim;
typedef struct { char pad[0x64]; u32 flag; } ctx_020919d8_t;
typedef struct { char pad[0xb0]; u16 field; } Obj0203c70c;
struct SndHandle;                   /* game/library_objects.h: the handle of an entry */
struct SoundStreamPlayer;           /* game/sound.h */
struct Obj;
struct Func02087558Self;
extern Global gSound;
extern Obj gSoundEntries[];
extern GlobalAnim gSoundCategoryVolumes[];
extern Group gSoundTrackFades[];
extern ctx_020919d8_t gSoundLoaderThread;
extern void Sound_Shutdown(void);
extern void Sound_UpdateSpatialSound(struct SoundEntry *entry);
extern int Sound_ApplyPlayLimit(struct SoundEntry *self, int idArg);
extern int Sound_UpdatePlaybackState(Obj *);
extern void Sound_SpeedUpAsValueFalls(Obj *);
extern void Sound_StopLinkedEntries(struct SoundEntry *entry, int frames);
extern void Sound_StopAndRestore(struct SoundEntry *entry, int frames);
extern int Sound_StopEffectsAtOrBelowPriority(u32 id, struct SoundEntry *exclude);
extern int Sound_IsOtherEntryActive(struct SoundEntry *self);
extern int Sound_GetPendingWork(void);
extern void Sound_FadeGlobalVolume(int index, int target, u16 frames);
extern int Sound_SetVolume(int id, int volume, u16 frames);
extern int Sound_SetPan(int id, int volume, u16 frames);
/* The definition takes unsigned short frames; declared so, the ramp's count is loaded unsigned here
 * and the bytes differ. */
extern int Sound_SetPitch(int id, int target, int frames, int relative);
extern int Sound_SetTempo(int id, int);
extern int func_0203824c(int a, int b);
extern int func_0203825c(int a, int b);
extern int Sound_StepLinearRamp(Anim *);
extern int Sound_StepTrackFade(ShortAnim *);
extern int Sound_FadeChannelVolume(int id, u32 mask, int target, u16 frames);
extern void Sound_UpdateStreams(void);
extern int Sound_StartStream(struct SoundStreamPlayer *player);
extern int func_0203c6e4(struct SoundStreamPlayer *player);
extern int Sound_IsStreamMissingOrEnded(Obj0203c70c *);
extern void NNS_SndMain(void);
extern int NNS_SndWaveOutIsPlaying(struct Obj *);
extern void NNS_SndWaveOutSetVolume(struct Func02087558Self *self, int);
extern void Snd_SetHandleTrackVolume(struct SndHandle *handle, int tracks, int volume);
extern int NNS_SndArcPlayerStartSeqArcEx(void *handle, int playerGroup, int bankNo, int priority,
        int seqArcNo, int index);
struct SndHandle;
extern int NNS_SndArcPlayerStartSeqEx(struct SndHandle *handle, int slot, int, int, int);
extern int Snd_CountUnsentCommands(void);

/* The original loads the index twice in a row. The compiler does that when only one of the two goes
 * through a pointer to const, and merges them otherwise. */
static inline u16 getIndex(const Obj *p) { return p->index; }

void Sound_UpdatePlayback(void) {
    int i, n;
    int changed;
    Obj *p = gSoundEntries;

    if (gSound.flags & 0x8000) {
        i = gSound.tick;
        if (i == 0) i = 1;
        if (i > 4) i = 4;
        gSound.tick = i;
        changed = 0;
        for (i = 0; i < 3; i++)
            if (Sound_StepLinearRamp(&gSoundCategoryVolumes[i].anim)) changed = 1;
        if (Snd_CountUnsentCommands() < 0xdc) {
            Sound_UpdateStreams();
            if (Snd_CountUnsentCommands() < 0xc0) {
                for (n = 0; n < 28; n++, p++) {
                    int mode;
                    Def *d;
                    u16 *speed;   /* a pointer: the original copies the tested value for the call */

                    if (p->slot < 0) continue;
                    if ((gSound.spatial & 0x80) && (p->spatial & 0x80)) Sound_UpdateSpatialSound(p);
                    if (p->delay != 0) p->delay -= gSound.tick;
                    mode = (p->id >> 20) & 15;
                    if (p->ctx && p->ctx->state != 1) {
                        if (p->ctx->state == 4) {
                            p->ctx->state = 3;
                            if (p->id & 0x1000000) {
                                if (!Sound_StopEffectsAtOrBelowPriority(p->id, p)) Sound_StopAndRestore(p, 0);
                            } else if (!Sound_IsOtherEntryActive(p)) {
                                p->ctx->retries--;
                                if (p->ctx->retries <= 0) Sound_StopAndRestore(p, 0);
                            }
                        }
                        continue;
                    }
                    if (p->flags & 0x4000) {
                        if (mode == 4 && !func_0203c6e4(p->handle)) continue;
                        p->flags &= ~0x4000;
                        if (p->flags & 0x800) continue;
                        d = &gSound.defs[(u16)p->id];
                        Sound_ApplyPlayLimit(p, 0);
                        if (p->slot < 0) continue;
                        /* The jumps to setup and apply: the original has each block once. */
                        switch (mode) {
                        case 2:
                        case 3:
                            if (!NNS_SndArcPlayerStartSeqArcEx(&p->handle, p->slot, -1, -1, d->id, d->param)) {
                                continue;
                            }
                            goto setup;
                        case 1:
                            if (!NNS_SndArcPlayerStartSeqEx((struct SndHandle *)&p->handle,p->slot, -1, d->kind & 0x7f, d->id)) {
                                continue;
                            }
                            if (p->slot < 4) {
                                Group *group = &gSoundTrackFades[p->slot];
                                int channel;
                                for (channel = 0; channel < 16; channel++) {
                                    int value = group->ch[channel].current >> 8;
                                    if (value != 127) Sound_FadeChannelVolume((int)p, channel, value, 0);
                                }
                            }
setup:
                            if (p->base) Sound_SetPitch((int)p, p->base, p->pitch.frames, 0);
                            speed = &p->speed;
                            if (p->speed) Sound_SetTempo((int)p, *speed);
                            if (p->a) func_0203824c((int)p, p->a);
                            if (p->b) func_0203825c((int)p, p->b);
apply:
                            Sound_SetVolume((int)p, p->volume, p->fade);
                            if (p->pan != 0x40) Sound_SetPan((int)p, p->pan, 0);
                            if ((p->flags & 0x100) && p->link) {
                                if (p->link->link == p) {
                                    p->link->link = 0;
                                    Sound_StopLinkedEntries(p->link, p->fade);
                                }
                                p->link = 0;
                                p->flags &= ~0x100;
                            }
                            break;
                        case 4:
                            if (!Sound_StartStream(p->handle)) {
                                Sound_StopLinkedEntries(p, 0);
                                continue;
                            }
                            goto apply;
                        }
                        if (d->flags >> 4) {
                            int value = (15 - (d->flags >> 4)) * 127 >> 4;
                            gSound.count++;
                            Sound_FadeGlobalVolume(0, value, 8);
                        }
                        continue;
                    }
                    if (p->flags & 0x2800) continue;
                    if (mode == 5 && Sound_StepLinearRamp(&p->anim)) {
                        NNS_SndWaveOutSetVolume(p->handle, p->anim.current >> 8);
                        if (p->anim.current == 0 && (p->flags & 0x400)) {
                            Sound_StopAndRestore(p, 0);
                            continue;
                        }
                    }
                    if (n < 4 && gSoundTrackFades[n].active) {
                        ShortAnim *a = gSoundTrackFades[n].ch;
                        int bit = 1;
                        int mask = gSoundTrackFades[n].active;
                        while (mask) {
                            if (mask & 1) {
                                if (!Sound_StepTrackFade(a)) gSoundTrackFades[n].active &= ~bit;
                                Snd_SetHandleTrackVolume((struct SndHandle *)&p->handle, (u16)bit,
                                              a->current >> 8);
                            }
                            bit <<= 1;
                            a++;
                            mask >>= 1;
                        }
                    }
                    if (Sound_UpdatePlaybackState(p)) continue;
                    if (p->slot < 0) continue;
                    if (Sound_StepLinearRamp(&p->pitch)) {
                        Sound_SetPitch((int)p, (short)(p->pitch.current >> 8), 0, 0);
                    }
                    if (changed & 1) Sound_SetVolume((int)p, p->volume, 0);
                    if (p->active) Sound_SpeedUpAsValueFalls(p);
                    if (!(p->flags & 1) && p->stream && p->index) {
                        u8 *s = p->stream + getIndex(p);
                        int elapsed = p->elapsed + gSound.tick;
                        while (1) {
                            int v = *s;
                            if (v == 255) {
                                p->command = 0;
                                p->index = 0;
                                break;
                            }
                            p->command = v & 7;
                            if (elapsed < (v >> 3)) break;
                            elapsed -= v >> 3;
                            /* Not an if: the original stores the zero again. */
                            if (p->command != 7) {
                                p->command = p->command ? p->command | 0x80 : p->command;
                            }
                            p->index++;
                            s++;
                        }
                        p->elapsed = elapsed;
                    }
                    if (mode == 4) {
                        if (!(p->flags & 1) && Sound_IsStreamMissingOrEnded(p->handle)) Sound_StopAndRestore(p, -1);
                    } else if (mode == 5) {
                        if (!NNS_SndWaveOutIsPlaying(p->handle)) Sound_StopAndRestore(p, -1);
                    } else if (!p->handle) {
                        Sound_StopAndRestore(p, -1);
                    }
                }
                if ((gSound.flags & 8) && Sound_GetPendingWork()) OS_WakeupThreadDirect(&gSoundLoaderThread);
                if ((gSound.flags & 0x2000) && !Sound_IsOtherEntryActive(0)) Sound_Shutdown();
            }
        }
        NNS_SndMain();
    }
    gSound.tick = 0;
}
