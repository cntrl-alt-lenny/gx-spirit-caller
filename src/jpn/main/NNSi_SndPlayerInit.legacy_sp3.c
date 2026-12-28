#include <nnsys/fnd.h>

#include "../game/library_objects.h"

/* Byte offsets of the two links in SndSeqPlayer. */
#define GROUP_LINK_OFFSET 0x0c
#define PRIORITY_LINK_OFFSET 0x14

extern FndList gSndSeqPlayerPriorityList;
extern FndList gSndFreeSeqPlayers;
extern SndSeqPlayer gSndSeqPlayers[];
extern SndPlayerGroup gNNSi_SndPlayers[];

void NNSi_SndPlayerInit(void) {
    int i;
    SndSeqPlayer *player;
    SndPlayerGroup *group;

    NNS_FndInitList(&gSndSeqPlayerPriorityList, PRIORITY_LINK_OFFSET);
    NNS_FndInitList(&gSndFreeSeqPlayers, PRIORITY_LINK_OFFSET);
    player = gSndSeqPlayers;
    for (i = 0; i < 16; i++, player++) {
        player->status = SND_SEQPLAYER_STOPPED;
        player->playerNo = i;
        NNS_FndAppendListObject(&gSndFreeSeqPlayers, player);
    }
    group = gNNSi_SndPlayers;
    for (i = 0; i < 32; i++, group++) {
        NNS_FndInitList(&group->playerList, GROUP_LINK_OFFSET);
        NNS_FndInitList(&group->heapList, 0);
        group->volume = 127;
        group->maxPlayers = 1;
        group->channels = 0;
    }
}
