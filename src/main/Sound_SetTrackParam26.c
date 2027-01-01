#include "game/sound_playback.h"

/* Sets track parameter 26 of the sound with this id and leaves 25. Returns 0 when there is no
 * such sound or it is a stream. */
int Sound_SetTrackParam26(int id, int value) {
    return Sound_SetTrackParams26And25(id, value, (int)~0);
}
