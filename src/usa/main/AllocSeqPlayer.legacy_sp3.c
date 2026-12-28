#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern char gSndFreeSeqPlayers[];
extern char gSndSeqPlayerPriorityList[];
extern void ForceStopSeq(SndSeqPlayer *player);
extern void InsertPrioList(SndSeqPlayer *player);

SndSeqPlayer *AllocSeqPlayer(int lvl) {
    SndSeqPlayer *n = NNS_FndGetNextListObject(gSndFreeSeqPlayers, 0);

    if (n == 0) {
        n = NNS_FndGetNextListObject(gSndSeqPlayerPriorityList, 0);
        if (lvl < n->priority) {
            return 0;
        }
        ForceStopSeq(n);
    }
    NNS_FndRemoveListObject(gSndFreeSeqPlayers, n);
    n->priority = lvl;
    InsertPrioList(n);
    return n;
}
