#ifndef GAME_SYSTEM_VALUES_H_
#define GAME_SYSTEM_VALUES_H_

#include "game/types.h"

extern unsigned int gSummonViewCount;
extern unsigned int gOsConsoleType;
extern unsigned char gTaskQueueMasks[12];
extern const int gMbSegmentKinds[3];
extern unsigned int gMd5WordIndexTable[48];
extern unsigned char gDgtHash1PaddingByte[4];
extern unsigned char gGsAvailabilityReplyHeader[4];

extern void OS_GetLowEntropyData(u32 *out);

#endif
