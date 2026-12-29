#include "../game/heap_ops.h"
#include "../game/sequence_player.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

void InsertPlayerList(SndPlayerGroup *l, SndSeqPlayer *n) {
    SndSeqPlayer *p = NNS_FndGetNextListObject(&l->playerList, 0);

    if (p != 0) {
        do {
            if (n->priority < p->priority) {
                break;
            }
            p = NNS_FndGetNextListObject(&l->playerList, p);
        } while (p != 0);
    }
    NNS_FndInsertListObject(&l->playerList, p, n);
    n->group = l;
}
