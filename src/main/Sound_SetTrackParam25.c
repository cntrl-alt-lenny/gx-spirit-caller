#include "game/sound_playback.h"

/* Sets track parameter 25 of the sound with this id and leaves 26. Returns 0 when there is no
 * such sound or it is a stream. */
int Sound_SetTrackParam25(int id, int value) {
    return Sound_SetTrackParams26And25(id, -1, value);
}
