#ifndef GAME_SEQUENCE_PLAYER_H_
#define GAME_SEQUENCE_PLAYER_H_

#include "../game/library_objects.h"

/* Allocate sound players and heaps and control sequence playback. */

extern SndSeqPlayer *AllocSeqPlayer(int lvl);
extern void ForceStopSeq(SndSeqPlayer *player);
extern void InitPlayer(SndSeqPlayer *player);
extern void InsertPlayerList(SndPlayerGroup *l, SndSeqPlayer *n);
extern void InsertPrioList(SndSeqPlayer *player);
extern int NNS_SndAllocAlarm(void);
extern void NNS_SndFreeAlarm(int bit);
extern void NNS_SndHandleReleaseSeq(SndHandle *handle);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose,
    int disposeArg1, int disposeArg2);
extern void NNS_SndHeapClear(SndHeap *heap);
extern void *NNS_SndHeapCreate(char *ptr, int size);
extern void NNS_SndHeapDestroy(struct SndHeap *p);
extern void NNS_SndInit(void);
extern void NNS_SndMain(void);
extern int NNS_SndPlayerCreateHeap(int groupIndex, SndHeap *pool, int size);
extern void NNS_SndPlayerMoveVolume(SndHandle *handle, int volume, int frames);
extern void NNS_SndPlayerPause(void *handle, int paused);
extern void NNS_SndPlayerSetAllocatableChannel(int idx, int arg);
extern void NNS_SndPlayerSetInitialVolume(SndHandle *handle, unsigned char b);
extern void NNS_SndPlayerSetPlayableSeqCount(int idx, int v);
extern void NNS_SndPlayerSetSeqArcNo(SndHandle *p, int b, int c);
extern void NNS_SndPlayerSetSeqNo(SndHandle *handle, int seqNo);
extern void NNS_SndPlayerSetTrackPitch(SndHandle *handle, unsigned int trackMask, int pitch);
extern void NNS_SndPlayerSetVolume(SndHandle *handle, int b);
extern void NNS_SndPlayerStopSeq(SndHandle *handle, int frames);
extern void NNS_SndPlayerStopSeqAll(int frames);
extern void NNS_SndSetMonoFlag(int n);
extern void NNS_SndStopSoundAll(void);
extern void NNSi_SndFaderInit(SndFader *fader);
extern int NNSi_SndFaderIsFinished(SndFader *fader);
extern void NNSi_SndFaderUpdate(SndFader *fader);
extern SndHeap *NNSi_SndPlayerAllocHeap(int idx, SndSeqPlayer *o);
extern SndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(SndHandle *a, int idx, int id);
extern void NNSi_SndPlayerFreeSeqPlayer(void *p);
extern void NNSi_SndPlayerInit(void);
extern void NNSi_SndPlayerMain(void);
extern void NNSi_SndPlayerPause(SndSeqPlayer *player, int paused);
extern void NNSi_SndPlayerStartSeq(SndSeqPlayer *player, const unsigned char *data, int offset,
    void *bank);
extern void NNSi_SndPlayerStopSeq(SndSeqPlayer *player, int frames);
extern void *NNSi_SndSeqArcGetSeqInfo(void *seqArc, int index);
extern int NewSection(SndHeap *p);
extern void SetPlayerPriority(SndSeqPlayer *player, int priority);
extern void ShutdownPlayer(SndSeqPlayer *player);
extern void Snd_ClearHandle(SndHandle *p);
extern void Snd_SetChannelPriority(SndHandle *handle, int priority);
extern void Snd_SetHandleTrackPan(SndHandle *handle, unsigned int trackMask, int pan);
extern void Snd_SetHandleTrackParam25(SndHandle *handle, unsigned int trackMask, int value);
extern void Snd_SetHandleTrackParam26(SndHandle *handle, unsigned int trackMask, int value);
extern void Snd_SetHandleTrackVolume(SndHandle *handle, int tracks, int volume);
extern void Snd_SetTempoRatio(SndHandle *handle, int ratio);
extern void Snd_WriteTrackParam25(int playerNumber, int trackMask, int value);
extern void Snd_WriteTrackParam26(int playerNumber, int trackMask, int value);
extern int StartSeq(SndHandle *handle, int playerGroup, int bankNo, int priority, SndSeqInfo *info,
    int seqNo);
extern int StartSeqArc(SndHandle *handle, int playerGroup, int bankNo, int priority,
    SndSeqArcSeqInfo *info, SndSeqFile *seqArc, int seqArcNo, int index);

typedef struct SndArcPlayerInfo {
    unsigned char maxPlayableSequences;
    unsigned char pad1;
    unsigned short channelMask;
    int heapSize;
} SndArcPlayerInfo;

#endif /* GAME_SEQUENCE_PLAYER_H_ */
