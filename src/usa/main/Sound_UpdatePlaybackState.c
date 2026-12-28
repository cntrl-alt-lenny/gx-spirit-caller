#include "../game/sound.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern void Sound_SetPauseState(SoundEntry *p, u8 b, u8 c);
extern void Sound_ResumeWaitingMusic(void);
extern void Sound_StopFlaggedMusic(int a);
extern int Sound_UpdateCurrentMusicSlot(void);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);
extern int Sound_SetTempo(int id, int v);
extern int Sound_ReleaseOrReloadWaves(SoundLoadRequest *request, int flags, int release);
struct SoundStreamPlayer;
extern int Sound_CreateStream(struct SoundStreamPlayer **owner, int index, int id, int saved);
extern int Sound_StartStream(SoundStreamPlayer *player);
extern void Sound_StopEntryStream(struct SoundStreamPlayer **p, int fadeFrames);
extern int Sound_GetStreamPosition(SoundStreamPlayer *ctx);
extern void NNS_SndPlayerPause(int *p, int arg1);
int Sound_UpdatePlaybackState(SoundEntry *p) {
 int flags = p->flags;
 int state;
 int mode;
 if (flags & 0x400) return 0;
 if (p->load->state != 1) return 1;
 if (flags & 0x18) {
  p->nextPauseState = 0;
  if (flags & 0x10) {
   flags &= ~0x10;
   if (flags & 4) {
    if ((p->pauseState & 15) >= 4) p->nextPauseState = 1;
   } else { p->pauseState = 1; flags |= 4; }
  } else {
   flags &= ~8;
   if (flags & 4) {
    if ((p->pauseState & 15) < 4) p->nextPauseState = 4;
   } else { p->pauseState = 4; flags |= 4; }
  }
  p->flags = flags;
 }
 if (!(flags & 4)) return 0;
 flags = p->flags & ~1;
 state = p->pauseState;
 if (state == 3) flags |= 1;
 p->flags = flags;
 if (!(state & 0x80) && p->nextPauseState) {
  state = p->pauseState = p->nextPauseState; p->nextPauseState = 0;
 }
 mode = (p->id >> 20) & 15;
 switch (state & 15) {
 case 1:
  if (!(state & 0x80)) {
   p->pauseState |= 0x80;
   p->pauseVolume = 0;
   Sound_SetVolume((int)p, p->volume, p->pauseFrames);
  }
  { int delay = p->pauseFrames - 1; p->pauseFrames = delay; if (delay + 1 <= 0) Sound_SetPauseState(p, 2, 6); }
  break;
 case 2:
  if (!(state & 0x80)) p->pauseState |= 0x80;
  if (mode == 4) {
   p->streamPosition = Sound_GetStreamPosition(p->handle);
   Sound_StopEntryStream(&p->stream, 0);
  } else if (!(p->flags & 2) && mode == 1) {
   NNS_SndPlayerPause((int *)&p->handle, 1);
   Sound_ReleaseOrReloadWaves(p->load, 0, 1);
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
    if (p->load->loadFlags & 0x80) { p->pauseState |= 0x80; break; }
    if (!Sound_ReleaseOrReloadWaves(p->load, 0, 0)) return 1;
    p->load->unk0 = 0;
    p->load->state = 3;
   } else {
    Sound_StopEntryStream(&p->stream, 0);
    p->handle = 0;
    if (!Sound_CreateStream(&p->stream, p->channel, p->id, p->streamPosition)) return 1;
   }
   p->pauseState |= 0x80;
  } else {
   int ready = 0;
   if (p->load->state == 1) ready = 1;
   if (ready & 1) Sound_SetPauseState(p, 5, 2);
  }
  break;
 case 5:
  if (!(state & 0x80)) {
   p->pauseState |= 0x80;
   if (mode == 4) {
    if (!Sound_StartStream(p->handle)) p->pauseState &= ~0x80;
    else Sound_SetPauseState(p, 6, 2);
   } else {
    NNS_SndPlayerPause((int *)&p->handle, 0);
    p->pauseTimer = 4;
    Sound_SetTempo((int)p, 0x1000);
   }
  } else {
   if (--p->pauseTimer == 0) {
    Sound_SetTempo((int)p, 0x100);
    Sound_SetPauseState(p, 6, 2);
   }
  }
  break;
 case 6:
  p->flags &= ~0x100;
  Sound_StopFlaggedMusic(p->resumeFrames);
  p->pauseVolume = 0x7f;
  Sound_SetVolume((int)p, p->volume, p->resumeFrames);
  p->flags &= 0xffffefe0;
  p->pauseState = 0;
  Sound_UpdateCurrentMusicSlot();
  break;
 }
 return 1;
}



