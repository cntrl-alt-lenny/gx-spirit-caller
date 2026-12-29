#ifndef GAME_SOUND_HANDLE_H_
#define GAME_SOUND_HANDLE_H_

struct SndSeqPlayer;
typedef struct SndHandle {
    struct SndSeqPlayer *player;
} SndHandle;

typedef struct WaveChannel {
    int channel;
    int unk4;
    int active;
    int commandFinished;
    unsigned int commandTag;
} WaveChannel;

extern int NNS_SndWaveOutIsPlaying(WaveChannel *output);
extern void Snd_WaitForChannelStop(WaveChannel *handle);

#endif
