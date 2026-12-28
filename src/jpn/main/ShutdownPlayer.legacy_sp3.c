#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern FndList gSndSeqPlayerPriorityList; /* the players in use, lowest priority first */
extern FndList gSndFreeSeqPlayers; /* the free players */

/* Detaches a sequence player from its handle, group and heap and puts it back on the free list. */
void ShutdownPlayer(SndSeqPlayer *player) {
    SndHandle *handle = player->handle;

    if (handle != 0) {
        handle->player = 0;
        player->handle = 0;
    }

    SndPlayerGroup *group = player->group;
    NNS_FndRemoveListObject(group, player);
    player->group = 0;

    SndPlayerHeap *heap = player->heap;
    if (heap != 0) {
        NNS_FndAppendListObject(&group->heapList, heap);
        heap = player->heap;
        heap->player = 0;
        player->heap = 0;
    }

    NNS_FndRemoveListObject(&gSndSeqPlayerPriorityList, player);
    NNS_FndAppendListObject(&gSndFreeSeqPlayers, player);
    player->status = SND_SEQPLAYER_STOPPED;
}
