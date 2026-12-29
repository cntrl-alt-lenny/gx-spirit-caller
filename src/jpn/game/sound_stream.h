#ifndef GAME_SOUND_STREAM_H_
#define GAME_SOUND_STREAM_H_

#include "../game/sound.h"

/* Read, refill and play sound streams. */

extern int Sound_AllocStreamChannels(SoundStreamPlayer *player);
extern int Sound_CreateStream(SoundStreamPlayer **owner, int index, int id, int position);
extern void Sound_DecodeAdpcm(const unsigned char *in, short *out, int count, int start,
    SoundStreamChannel *state);
extern int Sound_DecodeAdpcmSamples(SoundStreamPlayer *self, void **buffers, int index);
extern SoundStreamPlayer *Sound_FindUrgentStream(void);
extern void Sound_FreeStreamBlocks(SoundStreamPlayer *p);
extern int Sound_GetStreamPosition(SoundStreamPlayer *ctx);
extern int Sound_GetStreamReserveLevel(SoundStreamPlayer *p);
extern int Sound_IsStreamLoaded(SoundStreamPlayer *player);
extern int Sound_ReadStreamAdpcmBlock(SoundStreamPlayer *self, int index);
extern int Sound_ReadStreamPcm(SoundStreamPlayer *self, void **buffers, int index);
extern void Sound_ReleaseStreamChannels(SoundStreamPlayer *player);
extern void Sound_SetStreamVolume(SoundStreamPlayer *player, int volume, unsigned short frames);
extern int Sound_StartStream(SoundStreamPlayer *player);
extern void Sound_StartStreamRamp88(SoundStreamPlayer *player, int target, int frames);
extern void Sound_StopStream(SoundStreamPlayer *player, int fadeFrames);
extern SoundStreamNode *Sound_TakeFreeStreamRequest(void);

#endif /* GAME_SOUND_STREAM_H_ */
