#include "game/sound_stream.h"
#include "game/sound.h"

SoundStreamPlayer *Sound_FindUrgentStream(void) {
    int i;
    int min = 0x10000000;
    SoundStreamPlayer *o = gSoundStreamPlayers;
    SoundStreamPlayer *best = 0;
    int v;
    int r;

    for (i = 0; i < SOUND_STREAM_PLAYER_COUNT; i++, o++) {
        if (o->flags & SOUND_STREAM_IN_USE) {
            r = Sound_GetStreamReserveLevel(o);
            if (o->flags & SOUND_STREAM_NOT_STARTED) {
                v = r * 23368;      /* instead of the samples times the timer of the header */
            } else {
                v = r * o->blockSamples;
                v = v * o->header->timer;
            }
            if (v < min) {
                min = v;
                best = o;
            }
        }
    }
    return best;
}
