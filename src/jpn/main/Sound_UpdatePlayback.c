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
typedef struct { char pad[0x56]; signed char count; char pad57; u8 state; } Context;
typedef struct S0203624c Obj;
struct S0203624c {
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
typedef struct { void *inner; } Outer_02087df4;
struct Obj;
struct Func02087558Self;
extern Global gSound;
extern Obj gSoundEntries[];
extern GlobalAnim data_0219b2f0[];
extern Group data_0219b470[];
extern ctx_020919d8_t data_0219b3b0;
extern void Sound_Shutdown(void);
extern void func_020351c8(Obj *self);
extern int func_0203537c(Obj *self, int idArg);
extern int func_0203546c(Obj *);
extern void func_0203587c(Obj *);
extern void Sound_StopLinkedEntries(Obj *, int);
extern void func_02036248(int, int);
extern int func_0203678c(u32 card, Obj *exclude);
extern int func_020372d8(Obj *self);
extern int func_02037a74(void);
extern void func_02037c04(int index, int target, u16 frames);
extern int Sound_SetVolume(int modeArg, int, int);
extern int func_02037f94(int id, int volume, u16 frames);
extern int Sound_SetPitch(int id, int target, int frames, int relative);
extern int func_02038118(int id, int);
extern int func_020381fc(int a, int b);
extern int func_0203820c(int a, int b);
extern int func_020385a8(Anim *);
extern int func_02038624(ShortAnim *);
extern int func_020387c0(int id, u32 mask, int target, u16 frames);
extern void func_0203acf4(void);
extern int Sound_StartStream(void *);
extern int func_0203c694(void *);
extern int func_0203c6bc(Obj0203c70c *);
extern void NNS_SndMain(void);
extern int NNS_SndWaveOutIsPlaying(struct Obj *);
extern void NNS_SndWaveOutSetVolume(struct Func02087558Self *self, int);
extern void func_02087d0c(Outer_02087df4 *, int, int);
extern int NNS_SndArcPlayerStartSeqArcEx(void *, int, int, int, int, int);
extern int NNS_SndArcPlayerStartSeqEx(void *handle, int slot, int, int, int);
extern int func_020953e0(void);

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
            if (func_020385a8(&data_0219b2f0[i].anim)) changed = 1;
        if (func_020953e0() < 0xdc) {
            func_0203acf4();
            if (func_020953e0() < 0xc0) {
                for (n = 0; n < 28; n++, p++) {
                    int mode;
                    Def *d;
                    u16 *speed;   /* a pointer: the original copies the tested value for the call */

                    if (p->slot < 0) continue;
                    if ((gSound.spatial & 0x80) && (p->spatial & 0x80)) func_020351c8(p);
                    if (p->delay != 0) p->delay -= gSound.tick;
                    mode = (p->id >> 20) & 15;
                    if (p->ctx && p->ctx->state != 1) {
                        if (p->ctx->state == 4) {
                            p->ctx->state = 3;
                            if (p->id & 0x1000000) {
                                if (!func_0203678c(p->id, p)) func_02036248((int)p, 0);
                            } else if (!func_020372d8(p)) {
                                p->ctx->count--;
                                if (p->ctx->count <= 0) func_02036248((int)p, 0);
                            }
                        }
                        continue;
                    }
                    if (p->flags & 0x4000) {
                        if (mode == 4 && !func_0203c694(p->handle)) continue;
                        p->flags &= ~0x4000;
                        if (p->flags & 0x800) continue;
                        d = &gSound.defs[(u16)p->id];
                        func_0203537c(p, 0);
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
                            if (!NNS_SndArcPlayerStartSeqEx(&p->handle, p->slot, -1, d->kind & 0x7f, d->id)) {
                                continue;
                            }
                            if (p->slot < 4) {
                                Group *group = &data_0219b470[p->slot];
                                int channel;
                                for (channel = 0; channel < 16; channel++) {
                                    int value = group->ch[channel].current >> 8;
                                    if (value != 127) func_020387c0((int)p, channel, value, 0);
                                }
                            }
setup:
                            if (p->base) Sound_SetPitch((int)p, p->base, p->pitch.frames, 0);
                            speed = &p->speed;
                            if (p->speed) func_02038118((int)p, *speed);
                            if (p->a) func_020381fc((int)p, p->a);
                            if (p->b) func_0203820c((int)p, p->b);
apply:
                            Sound_SetVolume((int)p, p->volume, p->fade);
                            if (p->pan != 0x40) func_02037f94((int)p, p->pan, 0);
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
                            func_02037c04(0, value, 8);
                        }
                        continue;
                    }
                    if (p->flags & 0x2800) continue;
                    if (mode == 5 && func_020385a8(&p->anim)) {
                        NNS_SndWaveOutSetVolume(p->handle, p->anim.current >> 8);
                        if (p->anim.current == 0 && (p->flags & 0x400)) {
                            func_02036248((int)p, 0);
                            continue;
                        }
                    }
                    if (n < 4 && data_0219b470[n].active) {
                        ShortAnim *a = data_0219b470[n].ch;
                        int bit = 1;
                        int mask = data_0219b470[n].active;
                        while (mask) {
                            if (mask & 1) {
                                if (!func_02038624(a)) data_0219b470[n].active &= ~bit;
                                func_02087d0c((Outer_02087df4 *)&p->handle, (u16)bit,
                                              a->current >> 8);
                            }
                            bit <<= 1;
                            a++;
                            mask >>= 1;
                        }
                    }
                    if (func_0203546c(p)) continue;
                    if (p->slot < 0) continue;
                    if (func_020385a8(&p->pitch)) {
                        Sound_SetPitch((int)p, (short)(p->pitch.current >> 8), 0, 0);
                    }
                    if (changed & 1) Sound_SetVolume((int)p, p->volume, 0);
                    if (p->active) func_0203587c(p);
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
                        if (!(p->flags & 1) && func_0203c6bc(p->handle)) func_02036248((int)p, -1);
                    } else if (mode == 5) {
                        if (!NNS_SndWaveOutIsPlaying(p->handle)) func_02036248((int)p, -1);
                    } else if (!p->handle) {
                        func_02036248((int)p, -1);
                    }
                }
                if ((gSound.flags & 8) && func_02037a74()) OS_WakeupThreadDirect(&data_0219b3b0);
                if ((gSound.flags & 0x2000) && !func_020372d8(0)) Sound_Shutdown();
            }
        }
        NNS_SndMain();
    }
    gSound.tick = 0;
}
