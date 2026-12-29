/* Sound_SetTrackParam26: thunk — `Sound_SetTrackParams26And25` with r2 = ~0. */

#include "../game/sound_playback.h"

int Sound_SetTrackParam26(int a, int b) {
    return Sound_SetTrackParams26And25(a, b, (int)~0);
}
