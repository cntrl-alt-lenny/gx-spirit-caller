#ifndef GAME_SHARED_WORK_H_
#define GAME_SHARED_WORK_H_

#include "game/console_settings.h"

typedef struct {
    unsigned char pad000[0x3c];
    unsigned int frameCount;           /* 0x03c */
    unsigned char pad040[0x40];
    ConsoleSettings settings; /* 0x080 */
    unsigned char pad0fc[0xec];
    unsigned int rtcReply[2];          /* 0x1e8: the clock's replies, see RtcCommonCallback */
    unsigned char pad1f0[0x198];
    unsigned int ready[2];     /* 0x388: callback tags of each processor */
    unsigned int unk390;
    unsigned short unk394;
    unsigned short pad396;
    unsigned short unk398;
    unsigned char pad39a[0x10];
    unsigned short touch[2];             /* 0x3aa: as TPi_TpCallback reads it */
} SharedWork;

#endif /* GAME_SHARED_WORK_H_ */
