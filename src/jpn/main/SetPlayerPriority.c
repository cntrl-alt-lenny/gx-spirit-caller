#include "../game/sequence_player.h"
#include <nnsys/fnd.h>
#include "../game/library_objects.h"

void SetPlayerPriority(SndSeqPlayer *player, int priority) {
    SndPlayerGroup *group = player->group;
    if (group != 0) {
        NNS_FndRemoveListObject(group, player);
        player->group = 0;
    }
    NNS_FndRemoveListObject(&gSndSeqPlayerPriorityList, player);
    player->priority = (unsigned char)priority;
    if (group != 0) {
        InsertPlayerList(group, player);
    }
    InsertPrioList(player);
}
