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
} WaveChannel;

#endif
