#ifndef GAME_SOUND_CAPTURE_H_
#define GAME_SOUND_CAPTURE_H_

#include "../game/library_objects.h"

/* Manage capture, stream channels and wave output. */

extern void AlarmCallback_capture(void *arg);
extern void AlarmCallback_stream(void *a);
extern void BeginSleep_stream(void *arg);
extern void EndSleep_stream(void *arg);
extern void ForceStopStrm(SndStrm *strm);
extern void FreeChannel(SndArcStrmPlayer *player);
extern int NNS_SndCaptureStartEffect(void *buffer, int size, int format, int sampleRate,
    int blocksPerBuffer, SndCaptureCallback callback, int arg);
extern void NNS_SndCaptureStopEffect(void);
extern void NNS_SndCaptureStopReverb(int frames);
extern int NNS_SndLockCapture(int mask);
extern int NNS_SndLockChannel(int mask);
extern int NNS_SndStrmAllocChannel(SndStrm *stream, int count, unsigned char *channels);
extern void NNS_SndStrmFreeChannel(SndStrm *stream);
extern void NNS_SndStrmInit(SndStrm *strm);
extern void NNS_SndStrmSetChannelPan(SndStrm *stream, int channel, int pan);
extern void NNS_SndStrmSetVolume(SndStrm *strm, int volume);
extern int NNS_SndStrmSetup(SndStrm *stream, int format, int waveBuffer, int totalBytes,
    int ticksPerSample, int blocksPerBuffer, SndStrmCallback callback, void *arg);
extern int NNS_SndStrmStart(SndStrm *strm);
extern void NNS_SndStrmStop(SndStrm *strm);
extern void NNS_SndUnlockCapture(unsigned int mask);
extern void NNS_SndUnlockChannel(int n);
extern void NNS_SndWaveOutFreeChannel(unsigned int *p);
extern void NNS_SndWaveOutSetPan(WaveChannel *self, int arg);
extern void NNS_SndWaveOutSetVolume(WaveChannel *self, int arg);
extern void NNS_SndWaveOutStop(WaveChannel *self);
extern void NNSi_SndCaptureBeginSleep(void);
extern void NNSi_SndCaptureEndSleep(void);
extern void NNSi_SndCaptureMain(void);
extern int NNSi_SndCaptureStart(int type, char *left, char *right, unsigned int size, int format,
    int optionBit28, int optionBit27, int loop, int sampleRate, int volume, int leftPan,
    int rightPan, int blocksPerBuffer, SndCaptureCallback callback, int arg);
extern void ShutdownStrm(SndStrm *strm);
extern int Snd_IsCaptureActive(void);
extern void Snd_MixToMono(short *a, short *b, unsigned int size, void *state);
extern void Snd_ProcessCaptureBuffer(char *left, char *right, int size, int format, int arg);
extern void Snd_ReleaseStreamPlayer(SndArcStrmPlayer *o);
extern void Snd_RunCaptureThread(void);
extern void Snd_SelectCaptureEffect(int effect);
extern int Snd_StartCaptureEffect(void *buffer, int size, int effect);
extern void Snd_StartCaptureThread(int prio);
extern void Snd_StopActiveStreams(int arg);
extern void Snd_StopCaptureMode2(void);
extern void Snd_StopCaptureThread(void);
extern void Snd_StopStreamPlayer(SndArcStrmPlayer *player);
extern void StopStrm(SndArcStrmPlayer *player, int frames);
extern void StrmCallback(SndStrm *strm, int status);

#endif /* GAME_SOUND_CAPTURE_H_ */
