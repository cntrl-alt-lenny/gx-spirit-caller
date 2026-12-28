#include "../game/sound.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Ctx_0203c650 Ctx_0203c650;
typedef struct Obj {
 SoundLoadRequest *ctx; void *handle; char pad8[0x1e]; signed char value;
 char pad27; u8 volume; char pad29[4]; u8 timer, delay, end;
 char pad30[4]; u32 id; int saved; char pad3c[0x2c]; u16 flags;
 char pad6a[2]; u8 slot; char pad6d[3]; u8 state, pending;
} Obj;
typedef Obj state_b70_t;
extern void Sound_SetPauseState(state_b70_t *p, u8 b, u8 c);
extern void Sound_ResumeWaitingMusic(void);
extern void Sound_StopFlaggedMusic(int a);
extern int Sound_UpdateCurrentMusicSlot(void);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);
extern int Sound_SetTempo(int id, int v);
extern int Sound_ReleaseOrReloadWaves(SoundLoadRequest *request, int flags, int release);
extern int Sound_CreateStream(void **owner, int index, int id, int saved);
extern int Sound_StartStream(SoundStreamPlayer *player);
extern void Sound_StopEntryStream(void **p, unsigned short fadeFrames);
extern int Sound_GetStreamPosition(Ctx_0203c650 *ctx);
extern void NNS_SndPlayerPause(int *p, int arg1);
int Sound_UpdatePlaybackState(Obj *p) {
 int flags = p->flags;
 int state;
 int mode;
 if (flags & 0x400) return 0;
 if (p->ctx->state != 1) return 1;
 if (flags & 0x18) {
  p->pending = 0;
  if (flags & 0x10) {
   flags &= ~0x10;
   if (flags & 4) {
    if ((p->state & 15) >= 4) p->pending = 1;
   } else { p->state = 1; flags |= 4; }
  } else {
   flags &= ~8;
   if (flags & 4) {
    if ((p->state & 15) < 4) p->pending = 4;
   } else { p->state = 4; flags |= 4; }
  }
  p->flags = flags;
 }
 if (!(flags & 4)) return 0;
 flags = p->flags & ~1;
 state = p->state;
 if (state == 3) flags |= 1;
 p->flags = flags;
 if (!(state & 0x80) && p->pending) {
  state = p->state = p->pending; p->pending = 0;
 }
 mode = (p->id >> 20) & 15;
 switch (state & 15) {
 case 1:
  if (!(state & 0x80)) {
   p->state |= 0x80;
   p->volume = 0;
   Sound_SetVolume((int)p, p->value, p->delay);
  }
  { int delay = p->delay - 1; p->delay = delay; if (delay + 1 <= 0) Sound_SetPauseState(p, 2, 6); }
  break;
 case 2:
  if (!(state & 0x80)) p->state |= 0x80;
  if (mode == 4) {
   p->saved = Sound_GetStreamPosition(p->handle);
   Sound_StopEntryStream(&p->handle, 0);
  } else if (!(p->flags & 2) && mode == 1) {
   NNS_SndPlayerPause((int *)&p->handle, 1);
   Sound_ReleaseOrReloadWaves(p->ctx, 0, 1);
  }
  p->flags |= 1;
  Sound_UpdateCurrentMusicSlot();
  Sound_ResumeWaitingMusic();
  Sound_SetPauseState(p, 3, 4);
  break;
 case 3: return 1;
 case 4:
  if (!(state & 0x80)) {
   if (mode != 4) {
    if (mode != 1 || (p->flags & 2)) {
     Sound_SetPauseState(p, 6, 1);
     break;
    }
    if (p->ctx->loadFlags & 0x80) { p->state |= 0x80; break; }
    if (!Sound_ReleaseOrReloadWaves(p->ctx, 0, 0)) return 1;
    p->ctx->unk0 = 0;
    p->ctx->state = 3;
   } else {
    Sound_StopEntryStream(&p->handle, 0);
    p->handle = 0;
    if (!Sound_CreateStream(&p->handle, p->slot, p->id, p->saved)) return 1;
   }
   p->state |= 0x80;
  } else {
   int ready = 0;
   if (p->ctx->state == 1) ready = 1;
   if (ready & 1) Sound_SetPauseState(p, 5, 2);
  }
  break;
 case 5:
  if (!(state & 0x80)) {
   p->state |= 0x80;
   if (mode == 4) {
    if (!Sound_StartStream(p->handle)) p->state &= ~0x80;
    else Sound_SetPauseState(p, 6, 2);
   } else {
    NNS_SndPlayerPause((int *)&p->handle, 0);
    p->timer = 4;
    Sound_SetTempo((int)p, 0x1000);
   }
  } else {
   if (--p->timer == 0) {
    Sound_SetTempo((int)p, 0x100);
    Sound_SetPauseState(p, 6, 2);
   }
  }
  break;
 case 6:
  p->flags &= ~0x100;
  Sound_StopFlaggedMusic(p->end);
  p->volume = 0x7f;
  Sound_SetVolume((int)p, p->value, p->end);
  p->flags &= 0xffffefe0;
  p->state = 0;
  Sound_UpdateCurrentMusicSlot();
  break;
 }
 return 1;
}



