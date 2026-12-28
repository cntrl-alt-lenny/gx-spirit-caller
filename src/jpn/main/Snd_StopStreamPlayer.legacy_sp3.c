#include <nitro/os_sync.h>
#include "../game/library_objects.h"

extern void *data_021a5760; /* when not NULL it has a mutex of its own at +0x4c8 */
extern void NNS_SndStrmStop(SndStrm *strm);
extern void Snd_ReleaseStreamPlayer(SndArcStrmPlayer *player);

extern char gSndStreamPlayerMutex[]; /* mutex of the stream players */

/* Stops a stream player at once and releases it, under the mutex of the stream players and, when
 * data_021a5760 is set, the one there. */
void Snd_StopStreamPlayer(SndArcStrmPlayer *player) {
    OS_LockMutex(gSndStreamPlayerMutex);
    if (data_021a5760 != 0) {
        OS_LockMutex((char *)data_021a5760 + 0x4c8);
    }

    if (player->flags.playing) {
        NNS_SndStrmStop(&player->strm);
    }
    if (player->flags.active) {
        player->stopCallback(player);
    }

    Snd_ReleaseStreamPlayer(player);

    OS_UnlockMutex(gSndStreamPlayerMutex);
    if (data_021a5760 != 0) {
        OS_UnlockMutex((char *)data_021a5760 + 0x4c8);
    }
}
