#include "../game/download_play.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern MbPlayer gMbRosterPlayers[];

/* Each roster beacon carries up to four child records. A version change restarts the roster. */
void Mb_SendGameInfoUpdate(int gameGroup, unsigned short groupId, unsigned char flags) {
    int i;
    unsigned int count;
    MbPlayer *member;
    int offset;
    u32 unsentPlayers;
    int playerBit;

    if (data_021a9770.version != data_021a9770.current->version) {
        Mb_RestartRosterUpdate();
    }
    gMbGameInfoBeacon.kind = MB_BEACON_ROSTER;
    gMbGameInfoBeacon.id = data_021a9770.current->id;
    gMbGameInfoBeacon.version = data_021a9770.version;
    gMbGameInfoBeacon.gameId = data_021a9770.current->gameId;
    gMbGameInfoBeacon.gameIndex = data_021a9770.current->gameIndex;
    gMbGameInfoBeacon.serial = data_021a9770.serial++;
    gMbGameInfoBeacon.index = data_021a9770.current->playerCount;
    gMbGameInfoBeacon.body.roster.players = data_021a9770.current->players;
    gMbGameInfoBeacon.body.roster.changedPlayers = data_021a9770.current->changedPlayers;
    if (gMbGameInfoCallbackTiming == 0 && gMbGameInfoSendCallback) {
        gMbGameInfoSendCallback(data_021a9770.current->gameId);
    }
    for (i = 0; i < (int)sizeof(gMbGameInfoBeacon.body.roster.unk68); i++) {
        gMbGameInfoBeacon.body.roster.unk68[i] = data_021a9770.current->unk4a8[i];
    }
    MIi_CpuClear16(0, gMbRosterPlayers, MB_ROSTER_PLAYERS * sizeof(MbPlayer));
    count = 0;
    member = gMbRosterPlayers;
    unsentPlayers = (u16)(data_021a9770.current->sentPlayers ^ data_021a9770.current->players);
    for (i = 0, offset = 0; i < MB_CHILD_COUNT; i++, offset += sizeof(MbPlayer)) {
        playerBit = 2 << i;
        if (unsentPlayers & playerBit) {
            MIi_CpuCopy16((u8 *)data_021a9770.current->members + offset, member, sizeof(MbPlayer));
            member++;
            count++;
            data_021a9770.current->sentPlayers |= playerBit;
            if (count == MB_ROSTER_PLAYERS) {
                break;
            }
        }
    }
    if (count < MB_ROSTER_PLAYERS) {
        gMbRosterPlayers[count].number = 0;
    }
    gMbGameInfoBeacon.checksum = 0;
    gMbGameInfoBeacon.checksum = Mb_ComputeGameInfoChecksum(gMbBeacon_Checksum, MB_CHECKSUM_SIZE);
    if (data_021a9770.current->sentPlayers == data_021a9770.current->players) {
        data_021a9770.state = MB_INFO_IDLE;
    }
    WM_SetGameInfo(0, &gMbGameInfoBeacon, MB_BEACON_SIZE, gameGroup, groupId, flags | 3);
    if (gMbGameInfoCallbackTiming == 1 && gMbGameInfoSendCallback) {
        gMbGameInfoSendCallback(data_021a9770.current->gameId);
    }
}
