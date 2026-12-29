/* Mb_SendGameInfoFragment: the next beacon carries the next part of the game's information. */
#include "../game/download_play.h"
#include <nitro/mi.h>

typedef unsigned char u8;

extern u8 gMbGameInfoBeacon_FragmentData[];

void Mb_SendGameInfoFragment(int gameGroup, unsigned short groupId, unsigned char flags) {
    u8 *end = &gMbGameInfoSendStatus.current->playerCount;

    if (gMbGameInfoSendStatus.cursor + MB_BEACON_DATA_SIZE <= end) {
        gMbGameInfoBeacon.body.fragmentSize = MB_BEACON_DATA_SIZE;
    } else {
        gMbGameInfoBeacon.body.fragmentSize = end - gMbGameInfoSendStatus.cursor;
        MIi_CpuClear16(0, gMbGameInfoBeacon_FragmentData + gMbGameInfoBeacon.body.fragmentSize,
            MB_BEACON_DATA_SIZE - gMbGameInfoBeacon.body.fragmentSize);
    }
    MIi_CpuCopy16(gMbGameInfoSendStatus.cursor, gMbGameInfoBeacon_FragmentData, gMbGameInfoBeacon.body.fragmentSize);
    gMbGameInfoBeacon.index = gMbGameInfoSendStatus.fragmentIndex;
    gMbGameInfoBeacon.count = gMbGameInfoSendStatus.fragmentCount;
    gMbGameInfoBeacon.kind = gMbGameInfoSendStatus.current->hasNoPicture;
    gMbGameInfoBeacon.id = gMbGameInfoSendStatus.current->id;
    gMbGameInfoBeacon.version = gMbGameInfoSendStatus.version;
    gMbGameInfoBeacon.gameId = gMbGameInfoSendStatus.current->gameId;
    gMbGameInfoBeacon.gameIndex = gMbGameInfoSendStatus.current->gameIndex;
    gMbGameInfoBeacon.serial = gMbGameInfoSendStatus.serial++;
    gMbGameInfoBeacon.checksum = 0;
    gMbGameInfoBeacon.checksum = Mb_ComputeGameInfoChecksum(gMbBeacon_Checksum, MB_CHECKSUM_SIZE);
    gMbGameInfoSendStatus.fragmentIndex++;
    if (gMbGameInfoSendStatus.fragmentIndex < gMbGameInfoSendStatus.fragmentCount) {
        gMbGameInfoSendStatus.cursor += MB_BEACON_DATA_SIZE;
    } else {
        gMbGameInfoSendStatus.state = MB_INFO_FRAGMENTS_SENT;
    }
    WM_SetGameInfo(0, &gMbGameInfoBeacon, MB_BEACON_SIZE, gameGroup, groupId, flags | 3);
}
