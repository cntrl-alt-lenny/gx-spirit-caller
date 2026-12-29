/* Sound_SetTrackParam25: thunk — `Sound_SetTrackParams26And25(a, -1, b, d)` (drop arg 2). */

#include "../game/sound_playback.h"

int Sound_SetTrackParam25(int a, int b) {
    return Sound_SetTrackParams26And25(a, -1, b);
}
