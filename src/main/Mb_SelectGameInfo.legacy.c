/* Mb_SelectGameInfo: the beacons go on to the next game of the list, after the last to the first. 0
 * if there is no game; then a beacon is set up without the flags that go with a game. */
#include "game/download_play.h"

int Mb_SelectGameInfo(void) {
    MbGameInfo *info;
    int gameGroup;

    if (data_021a9850.first == 0) {
        gameGroup = Mb_GetGameGroupId();
        WM_SetGameInfo(0, &gMbGameInfoBeacon, MB_BEACON_SIZE, gameGroup, Mb_GetTemporaryGroupId(), 8);
        return 0;
    }
    if (data_021a9850.current == 0 || data_021a9850.current->next == 0) {
        info = data_021a9850.first;
    } else {
        info = data_021a9850.current->next;
    }
    data_021a9850.current = info;
    MBi_ClearSendStatus();
    data_021a9850.version = data_021a9850.current->version;
    data_021a9850.state = MB_INFO_SELECTED;
    return 1;
}
