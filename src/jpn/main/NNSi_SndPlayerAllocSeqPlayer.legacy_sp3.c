#include "../game/sequence_player.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[];

SndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(SndHandle *a, int idx, int id) {
    SndPlayerGroup *e = &gNNSi_SndPlayers[idx];
    SndSeqPlayer *node;

    if (a->player != 0) {
        NNS_SndHandleReleaseSeq(a);
    }
    if (e->playerList.count >= (unsigned int)e->maxPlayers) {
        SndSeqPlayer *result = NNS_FndGetNextListObject(&e->playerList, 0);
        if (result == 0) {
            return 0;
        }
        if (id < result->priority) {
            return 0;
        }
        ForceStopSeq(result);
    }
    node = AllocSeqPlayer(id);
    if (node == 0) {
        return 0;
    }
    InsertPlayerList(e, node);
    node->handle = a;
    a->player = node;
    return node;
}
