#ifndef GAME_SOUND_STREAM_H_
#define GAME_SOUND_STREAM_H_

#include "game/sound.h"

/* Read, refill and play sound streams. */

extern int Sound_AllocStreamChannels(SoundStreamPlayer *player);
extern int Sound_CreateStream(SoundStreamPlayer **owner, int playerNo, int id, int position);
extern void Sound_DecodeAdpcm(const unsigned char *in, short *out, int count, int start,
    SoundStreamChannel *state);
extern int Sound_DecodeAdpcmSamples(SoundStreamPlayer *player, void **buffers, int index);
extern int Sound_GetSavedAdpcmState(SoundStreamPlayer *player, AdpcmState *out, int key,
                                    int channel);
extern void Sound_SkipAdpcmSamples(AdpcmState *state, const unsigned char *in, int count);
extern SoundStreamPlayer *Sound_FindUrgentStream(void);
extern void Sound_FreeStreamBlocks(SoundStreamPlayer *player);
extern int Sound_GetStreamPosition(SoundStreamPlayer *ctx);
extern int Sound_GetStreamReserveLevel(SoundStreamPlayer *player);
extern int Sound_IsStreamHeaderLoaded(SoundStreamPlayer *player);
extern int Sound_ReadStreamAdpcmBlock(SoundStreamPlayer *player, int index);
extern int Sound_ReadStreamPcm(SoundStreamPlayer *player, void **buffers, int index);
extern void Sound_ReleaseStreamChannels(SoundStreamPlayer *player);
extern void Sound_SetStreamVolume(SoundStreamPlayer *player, int volume, unsigned short frames);
extern int Sound_StartStream(SoundStreamPlayer *player);
extern void Sound_StartStreamFade(SoundStreamPlayer *player, int target, int frames);
extern void Sound_StopStream(SoundStreamPlayer *player, int fadeFrames);
extern SoundStreamNode *Sound_TakeFreeStreamRequest(void);

#endif /* GAME_SOUND_STREAM_H_ */
