#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern char gSndSeqPlayerPriorityList[];
extern void InsertPrioList(SndSeqPlayer *player);
extern void InsertPlayerList(SndPlayerGroup *a, SndSeqPlayer *p);

void SetPlayerPriority(SndSeqPlayer *player, int priority) {
    SndPlayerGroup *group = player->group;
    if (group != 0) {
        NNS_FndRemoveListObject(group, player);
        player->group = 0;
    }
    NNS_FndRemoveListObject(gSndSeqPlayerPriorityList, player);
    player->priority = (unsigned char)priority;
    if (group != 0) {
        InsertPlayerList(group, player);
    }
    InsertPrioList(player);
}
