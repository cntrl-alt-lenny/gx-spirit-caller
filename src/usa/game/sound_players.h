#ifndef GAME_SOUND_PLAYERS_H_
#define GAME_SOUND_PLAYERS_H_

#include "../game/library_objects.h"

extern unsigned char gSndArcWaveArcHeader[SND_WAVE_ARC_HEADER_SIZE];    /* for reading a header */
extern SndArcStrmPlayer gSndArcStrmPlayers[4];
extern SndPlayerGroup gNNSi_SndPlayers[32];
extern SndSeqPlayer gSndSeqPlayers[16];
extern PmCallback gSndBeginSleepCallback;
extern PmCallback gSndWakeCallbackInfo;
extern FndList gSndStreamCommandList;
extern SndCaptureEffect gSndCaptureEffect;

#endif /* GAME_SOUND_PLAYERS_H_ */
