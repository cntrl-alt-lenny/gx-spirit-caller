#include <nitro/mi.h>

#include "../game/download_play.h"

/* Copies the children into a game's information and counts who has joined, with the parent. */
void Mb_UpdateRosterAndMemberMask(unsigned char *info, const void *children, int joinedAids,
                                  int changedAids) {
    int i;
    unsigned char count = 1;

    MIi_CpuCopy16(children, ((MbGameInfo *)info)->members,
                  sizeof(((MbGameInfo *)info)->members));
    for (i = 0; i < MB_CHILD_COUNT; i++) {
        if (joinedAids & (2 << i)) {
            count++;
        }
    }
    ((MbGameInfo *)info)->playerCount = count;
    ((MbGameInfo *)info)->players = joinedAids | 1;
    ((MbGameInfo *)info)->changedPlayers = changedAids;
    ((MbGameInfo *)info)->version++;
}
