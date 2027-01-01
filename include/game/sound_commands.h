#ifndef GAME_SOUND_COMMANDS_H_
#define GAME_SOUND_COMMANDS_H_

#include "game/library_objects.h"

#include <nitro/snd.h>

extern SndCommand *gSndFreeCommands;
extern SndCommand *gSndPendingCommandHead;
extern SndCommand *gSndCommandListTail;
extern SndCommand *gSndFreeCommandTail;
extern unsigned int gSndFinishedCommandTag;
extern int gSNDi_ReplyReadIndex;
extern int gSndSentListWriteIndex;
extern int gSndWaitingCommandListCount;
extern unsigned int gSndCurrentCommandTag;
extern SndCommand gSndCommandPool[256];

/* Flags of SND_FlushCommand; SND_AllocCommand and SND_RecvCommandReply know only the first. */
#define SND_COMMAND_WAIT 1    /* wait instead of giving up */
#define SND_COMMAND_REQUEST 2 /* call RequestCommandProc after sending */

extern SndCommand *AllocCommand(void);
extern int IsCommandAvailable(void);
extern void SND_AlarmInit(void);
/* Return the command address or zero. Bit 0 requests a wait for a free command. */
extern int SND_AllocCommand(int flags);
extern void SND_AssignWaveArc(SndBank *bank, int slot, SndWaveArc *waveArc);
extern unsigned short SND_CalcChannelVolume(int v);
extern void SND_CommandInit(void);
extern int SND_CountWaitingCommand(void);
extern void SND_DestroyBank(SndBank *o);
extern void SND_DestroyWaveArc(SndWaveArc *obj);
extern int SND_GetChannelStatus(void);
extern int SND_GetNextInstData(SndBank *bank, SndInstData *inst, SndInstCursor *cursor);
extern int SND_GetPlayerStatus(void);
extern int SND_GetWaveDataAddress(SndWaveArc *waveArc, int index);
extern int SND_GetWaveDataCount(SndWaveArc *waveArc);
extern void SND_Init(void);
extern void SND_InvalidateBankData(int start, int end);
extern void SND_InvalidateSeqData(int start, int end);
extern void SND_InvalidateWaveData(int start, int end);
extern int SND_IsFinishedCommandTag(unsigned int arg);
extern void SND_LockChannel(int channels, int commandArg);
extern void SND_PauseSeq(int player, int paused);
extern void SND_PrepareSeq(int player, const unsigned char *data, int offset, void *bank);
extern void SND_PushCommand(SndCommand *command);
extern SndCommand *SND_RecvCommandReply(int flags);
extern void SND_ResetMasterPan(void);
extern void SND_SetChannelPan(int channels, int pan);
extern void SND_SetChannelVolume(int channels, int volume, int volumeHigh);
extern void SND_SetMasterPan(int pan);
extern void SND_SetOutputSelector(int leftSource, int rightSource, int channel1NotMixed,
    int channel3NotMixed);
extern void SND_SetPlayerChannelPriority(int a, int b);
extern void SND_SetPlayerTempoRatio(int a, int b);
extern void SND_SetPlayerVolume(int player, int volume);
extern void SND_SetTrackAllocatableChannel(int player, int tracks, int channels);
extern void SND_SetTrackVolume(int playerNumber, int trackMask, int value);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);
extern void SND_SetupAlarm(int slot, int delay, int interval, void (*handler)(void *), void *arg);
extern void SND_SetupCapture(int capture, int format, int buffer, int words, int loop,
    int optionBit28, int optionBit27);
extern void SND_SetupChannelPcm(int channel, int format, int data, int loop, int loopStart,
    int words, int volume, int volumeShift, int timer, int pan);
extern void SND_StartPreparedSeq(int player);
extern void SND_StartTimer(int channels, int capture, int alarms, int commandArg);
extern void SND_StopSeq(int player);
extern void SND_StopTimer(int channels, int capture, unsigned int alarms, int d);
extern void SND_UnlockChannel(int channels, int commandArg);
extern void SNDi_CallAlarmHandler(int code);
extern unsigned int SNDi_GetFinishedCommandTag(void);
extern void SNDi_IncAlarmId(int slot);
extern int SNDi_SetAlarmHandler(int slot, void (*handler)(void *), void *arg);
extern void SNDi_SetPlayerParam(int player, int param, int value, int commandArg);
extern void SNDi_SetSurroundDecay(int decay);
extern void SNDi_SetTrackParam(int playerNumber, int trackMask, int param, int value, int flag);
extern int Snd_CountFreeCommands(void);
extern int Snd_CountUnsentCommands(void);
extern void Snd_LockMutex(void);
extern void Snd_ResetInstrumentCursor(SndInstCursor *cursor, SndBank *bank);
extern void Snd_UnlockMutex(void);

/* The lists that were sent. The indices for writing and reading go back to 0 after the last one. */
#define SND_FLUSHED_LISTS 9
extern SndCommand *gSndFlushedCommands[SND_FLUSHED_LISTS];

#endif
