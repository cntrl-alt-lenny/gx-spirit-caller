#ifndef GAME_SOUND_SHARED_WORK_H_
#define GAME_SOUND_SHARED_WORK_H_

typedef struct {
    short slots[16];
    int count;
} PlayerEntry;

typedef struct {
    unsigned int finishedTag;
    int playerStatus;
    unsigned short channelStatus;
    short unk0a;
    char pad[0x14];
    PlayerEntry players[16];
    short tail[16];
} SoundSharedWork;

extern SoundSharedWork gSndSharedWorkBuffer;
extern SoundSharedWork *gSndSharedWork;

void SNDi_InitSharedWork(SoundSharedWork *work);

#endif
