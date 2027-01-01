#ifndef GAME_SOUND_PLAYBACK_H_
#define GAME_SOUND_PLAYBACK_H_

#include "game/sound_entry.h"

/* Play sound entries, adjust volume and tempo and update playback. */

/* With a nonzero idArg, return one if the waiting entries have reached the limit. */
extern int Sound_ApplyPlayLimit(SoundEntry *self, int idArg);
extern void Sound_ClearListenerFlags(void);
extern int Sound_ComputeEntryVolume(SoundEntry *entry);
extern void Sound_CountVBlank(void);
extern int Sound_FadeTrackVolume(int id, unsigned int trackMask, int volume,
    unsigned short frames);
extern void Sound_FadeCategoryVolume(int category, int target, unsigned short frames);
extern void Sound_FadeOutEntryCallback(void *entry, int frames);
extern int Sound_GetCurrentMusic(void);
extern int Sound_GetMusicLink(int music, int link);
extern int Sound_GetPendingWork(void);
extern unsigned int Sound_GetRandomBelow(int n);
extern unsigned int Sound_GetRandomValue(void);
extern int Sound_GetVowSizeOrOffset(int id, int wantSize);
extern int Sound_Init(char *name, char *base, int size, int priority, int arg);
extern void Sound_InitEntry(SoundEntry *entry, int id, int index);
extern int Sound_IsOtherEntryActive(SoundEntry *self);
extern int Sound_RequestPauseOrResume(int id, int mode, int pauseFrames, int unk30,
    int resumeFrames);
extern void Sound_ResetState(void);
extern void Sound_ResetTrackVolumes(unsigned int idx);
extern void Sound_ResumeWaitingMusic(void);
extern int Sound_SetEntryPause(SoundEntry *entry, int mode, int pauseFrames, int unk30,
    int resumeFrames);
extern void Sound_SetFaderValue(SoundRamp *ramp, int value);
extern int Sound_SetPan(int id, int pan, unsigned short frames);
extern void Sound_SetPauseState(SoundEntry *entry, unsigned char state, unsigned char next);
extern void Sound_SetRandomSeed(int seed);
extern int Sound_SetTempo(int id, int v);
extern int Sound_SetTrackParam25(int id, int value);
extern int Sound_SetTrackParam26(int id, int value);
extern int Sound_SetTrackParams26And25(int id, int param26, int param25);
extern void Sound_SpeedUpAsValueFalls(SoundEntry *o);
extern void Sound_Start(void);
extern int Sound_StartLinearRamp(SoundRamp *obj, int target, int frames);
extern SoundEntry *Sound_StartMusicWithOptionalLink(int music, int linkedMusic, int options,
    int fadeInFrames, int fadeOutFrames, int mode);
extern void Sound_StartRamp(SoundRamp *obj, int target, int frames);
extern int Sound_StartShortRamp(SoundShortRamp *ramp, int target, unsigned short frames);
extern int Sound_StepLinearRamp(SoundRamp *a);
extern int Sound_StepTrackFade(SoundShortRamp *a);
extern void Sound_Stop(void);
extern void Sound_StopCaptureEffect(void);
extern void Sound_StopEntry(SoundEntry *entry, int frames);
extern void Sound_StopFlaggedMusic(int a);
extern int Sound_UpdateCurrentMusicSlot(void);
extern void Sound_UpdatePlayback(void);
extern int Sound_UpdatePlaybackState(SoundEntry *entry);
extern void Sound_UpdatePlaybackThunk(void);
/* Match the playing or requested index. An entry address also selects its index. */
extern int Sound_VisitEntriesById(unsigned int id, void (*callback)(void *, int), int frames);

#endif /* GAME_SOUND_PLAYBACK_H_ */
