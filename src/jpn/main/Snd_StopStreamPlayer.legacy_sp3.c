#include "../game/sound_capture.h"
#include "../game/sound_buffers.h"
#include "../game/sound_mutexes.h"

#include <nitro/os_sync.h>
#include "../game/library_objects.h"

/* Stops a stream player at once and releases it, under the mutex of the stream players and, when
 * gSndStreamExtraCommandWork is set, the one there. */
void Snd_StopStreamPlayer(SndArcStrmPlayer *player) {
    OS_LockMutex(&gSndStreamPlayerMutex);
    if (gSndStreamExtraCommandWork != 0) {
        OS_LockMutex((struct OSMutex *)(gSndStreamExtraCommandWork + 0x4c8));
    }

    if (player->flags.playing) {
        NNS_SndStrmStop(&player->strm);
    }
    if (player->flags.active) {
        player->stopCallback(player);
    }

    Snd_ReleaseStreamPlayer(player);

    OS_UnlockMutex(&gSndStreamPlayerMutex);
    if (gSndStreamExtraCommandWork != 0) {
        OS_UnlockMutex((struct OSMutex *)(gSndStreamExtraCommandWork + 0x4c8));
    }
}
