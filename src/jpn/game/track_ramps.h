#ifndef GAME_TRACK_RAMPS_H_
#define GAME_TRACK_RAMPS_H_

#include "../game/sound_ramp.h"

/* The track volumes of one of the first four entries (gSoundTrackFades). */
typedef struct {
    unsigned short activeMask;      /* one bit per track that is ramping */
    unsigned short unk2;
    SoundShortRamp track[16];
} SoundTrackRamps;                  /* 0x84 bytes */

extern SoundTrackRamps gSoundTrackFades[];

#endif /* GAME_TRACK_RAMPS_H_ */
