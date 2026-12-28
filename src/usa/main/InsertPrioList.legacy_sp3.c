#include <nnsys/fnd.h>
#include "game/library_objects.h"

struct List {
    int head;
    int tail;
};
extern struct List gSndSeqPlayerPriorityList;
extern void NNS_FndInsertListObject(struct List *list, SndSeqPlayer *before,
    SndSeqPlayer *object);

void InsertPrioList(SndSeqPlayer *player) {
    SndSeqPlayer *p = NNS_FndGetNextListObject(&gSndSeqPlayerPriorityList, 0);

    if (p != 0) {
        do {
            if (player->priority < p->priority) {
                break;
            }
            p = NNS_FndGetNextListObject(&gSndSeqPlayerPriorityList, p);
        } while (p != 0);
    }
    NNS_FndInsertListObject(&gSndSeqPlayerPriorityList, p, player);
}
