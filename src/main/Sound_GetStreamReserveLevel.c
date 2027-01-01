/* Keep a single read of the flags for both tests. */
#include "game/sound_stream.h"
#include "game/sound.h"

/* How many blocks the reader is ahead of the playback; 8 for a player that is not in use, not
 * started or at its end, 2 while its header is not loaded. */
int Sound_GetStreamReserveLevel(SoundStreamPlayer *player) {
    unsigned short flags = player->flags;
    SoundStreamCursor *cursors;
    int ahead;

    if (!(flags & SOUND_STREAM_IN_USE)) {
        return 8;
    }
    if (player->isReady == 0) {
        return 2;
    }
    if (flags & (SOUND_STREAM_NOT_STARTED | SOUND_STREAM_NO_LOOP)) {
        return 8;
    }

    cursors = player->cursors;
    ahead = cursors[0].blockCount - cursors[1].blockCount;
    if (ahead <= 0) {
        ahead = 0;
    }
    return ahead;
}
