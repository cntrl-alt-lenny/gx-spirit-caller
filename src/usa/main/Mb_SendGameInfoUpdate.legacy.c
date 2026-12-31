#include "../game/download_play.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Each roster beacon carries up to four child records. A version change restarts the roster. */
void Mb_SendGameInfoUpdate(int gameGroup, unsigned short groupId, unsigned char flags) {
    int i;
    unsigned int count;
    MbPlayer *member;
    int offset;
    u32 unsentPlayers;
    int playerBit;

    if (gMbGameInfoSendStatus.version != gMbGameInfoSendStatus.current->version) {
        Mb_RestartRosterUpdate();
    }
    gMbGameInfoBeacon.kind = MB_BEACON_ROSTER;
    gMbGameInfoBeacon.id = gMbGameInfoSendStatus.current->id;
    gMbGameInfoBeacon.version = gMbGameInfoSendStatus.version;
    gMbGameInfoBeacon.gameId = gMbGameInfoSendStatus.current->gameId;
    gMbGameInfoBeacon.gameIndex = gMbGameInfoSendStatus.current->gameIndex;
    gMbGameInfoBeacon.serial = gMbGameInfoSendStatus.serial++;
    gMbGameInfoBeacon.index = gMbGameInfoSendStatus.current->playerCount;
    gMbGameInfoBeacon.body.roster.players = gMbGameInfoSendStatus.current->players;
    gMbGameInfoBeacon.body.roster.changedPlayers = gMbGameInfoSendStatus.current->changedPlayers;
    if (gMbGameInfoCallbackTiming == 0 && gMbGameInfoSendCallback) {
        gMbGameInfoSendCallback(gMbGameInfoSendStatus.current->gameId);
    }
    for (i = 0; i < (int)sizeof(gMbGameInfoBeacon.body.roster.unk68); i++) {
        gMbGameInfoBeacon.body.roster.unk68[i] = gMbGameInfoSendStatus.current->unk4a8[i];
    }
    MIi_CpuClear16(0, gMbGameInfoBeacon.body.roster.members,
        sizeof(gMbGameInfoBeacon.body.roster.members));
    count = 0;
    member = gMbGameInfoBeacon.body.roster.members;
    unsentPlayers = (u16)(gMbGameInfoSendStatus.current->sentPlayers ^ gMbGameInfoSendStatus.current->players);
    for (i = 0, offset = 0; i < MB_CHILD_COUNT; i++, offset += sizeof(MbPlayer)) {
        playerBit = 2 << i;
        if (unsentPlayers & playerBit) {
            MIi_CpuCopy16((u8 *)gMbGameInfoSendStatus.current->members + offset, member, sizeof(MbPlayer));
            member++;
            count++;
            gMbGameInfoSendStatus.current->sentPlayers |= playerBit;
            if (count == MB_ROSTER_PLAYERS) {
                break;
            }
        }
    }
    if (count < MB_ROSTER_PLAYERS) {
        gMbGameInfoBeacon.body.roster.members[count].number = 0;
    }
    gMbGameInfoBeacon.checksum = 0;
    gMbGameInfoBeacon.checksum = Mb_ComputeGameInfoChecksum(gMbGameInfoBeacon.checkedWords,
        sizeof(gMbGameInfoBeacon.checkedWords));
    if (gMbGameInfoSendStatus.current->sentPlayers == gMbGameInfoSendStatus.current->players) {
        gMbGameInfoSendStatus.state = MB_INFO_IDLE;
    }
    WM_SetGameInfo(0, &gMbGameInfoBeacon, MB_BEACON_SIZE, gameGroup, groupId, flags | 3);
    if (gMbGameInfoCallbackTiming == 1 && gMbGameInfoSendCallback) {
        gMbGameInfoSendCallback(gMbGameInfoSendStatus.current->gameId);
    }
}
