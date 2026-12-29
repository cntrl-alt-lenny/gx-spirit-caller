#ifndef GAME_SOUND_PLAYER_DATA_H_
#define GAME_SOUND_PLAYER_DATA_H_

extern int gSndCaptureMessageIndex;
extern char gSndStreamFreeCommandBuffers[];
extern const short gSndVolumeTenthDb[128];    /* tenths of a decibel for a volume of 0 to 127 */
extern int gSndInitialized;
extern signed char data_021a474c;
extern int data_021a4750;
extern int gSndStrmInitialized;
extern const unsigned char gSndTenthDbVolumeTable[724];
extern int gSndInitDone;
extern void *gSndCaptureMessageSlots[8];
extern void *gSndStrmBufferPointers[16];

#endif /* GAME_SOUND_PLAYER_DATA_H_ */
