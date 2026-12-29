/* Mb_SelectGameInfo: the beacons go on to the next game of the list, after the last to the first. 0
 * if there is no game; then a beacon is set up without the flags that go with a game. */
#include "../game/download_play.h"

int Mb_SelectGameInfo(void) {
    MbGameInfo *info;
    int gameGroup;

    if (gMbGameInfoSendStatus.first == 0) {
        gameGroup = Mb_GetGameGroupId();
        WM_SetGameInfo(0, &gMbGameInfoBeacon, MB_BEACON_SIZE, gameGroup, Mb_GetTemporaryGroupId(), 8);
        return 0;
    }
    if (gMbGameInfoSendStatus.current == 0 || gMbGameInfoSendStatus.current->next == 0) {
        info = gMbGameInfoSendStatus.first;
    } else {
        info = gMbGameInfoSendStatus.current->next;
    }
    gMbGameInfoSendStatus.current = info;
    MBi_ClearSendStatus();
    gMbGameInfoSendStatus.version = gMbGameInfoSendStatus.current->version;
    gMbGameInfoSendStatus.state = MB_INFO_SELECTED;
    return 1;
}
