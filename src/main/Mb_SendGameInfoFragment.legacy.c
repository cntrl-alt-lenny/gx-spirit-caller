/* Mb_SendGameInfoFragment: the next beacon carries the next part of the game's information. */
#include "game/download_play.h"
#include <nitro/mi.h>

typedef unsigned char u8;

extern u8 gMbGameInfoBeacon_FragmentData[];

void Mb_SendGameInfoFragment(int gameGroup, unsigned short groupId, unsigned char flags) {
    u8 *end = &data_021a9850.current->playerCount;

    if (data_021a9850.cursor + MB_BEACON_DATA_SIZE <= end) {
        gMbGameInfoBeacon.body.fragmentSize = MB_BEACON_DATA_SIZE;
    } else {
        gMbGameInfoBeacon.body.fragmentSize = end - data_021a9850.cursor;
        MIi_CpuClear16(0, gMbGameInfoBeacon_FragmentData + gMbGameInfoBeacon.body.fragmentSize,
            MB_BEACON_DATA_SIZE - gMbGameInfoBeacon.body.fragmentSize);
    }
    MIi_CpuCopy16(data_021a9850.cursor, gMbGameInfoBeacon_FragmentData, gMbGameInfoBeacon.body.fragmentSize);
    gMbGameInfoBeacon.index = data_021a9850.fragmentIndex;
    gMbGameInfoBeacon.count = data_021a9850.fragmentCount;
    gMbGameInfoBeacon.kind = data_021a9850.current->hasNoPicture;
    gMbGameInfoBeacon.id = data_021a9850.current->id;
    gMbGameInfoBeacon.version = data_021a9850.version;
    gMbGameInfoBeacon.gameId = data_021a9850.current->gameId;
    gMbGameInfoBeacon.gameIndex = data_021a9850.current->gameIndex;
    gMbGameInfoBeacon.serial = data_021a9850.serial++;
    gMbGameInfoBeacon.checksum = 0;
    gMbGameInfoBeacon.checksum = Mb_ComputeGameInfoChecksum(gMbBeacon_Checksum, MB_CHECKSUM_SIZE);
    data_021a9850.fragmentIndex++;
    if (data_021a9850.fragmentIndex < data_021a9850.fragmentCount) {
        data_021a9850.cursor += MB_BEACON_DATA_SIZE;
    } else {
        data_021a9850.state = MB_INFO_FRAGMENTS_SENT;
    }
    WM_SetGameInfo(0, &gMbGameInfoBeacon, MB_BEACON_SIZE, gameGroup, groupId, flags | 3);
}
