#include "../game/download_play.h"

void MB_InitSendGameInfoStatus(void) {
    gMbGameInfoSendStatus.first = 0;
    gMbGameInfoSendStatus.current = 0;
    gMbGameInfoSendStatus.state = MB_INFO_IDLE;
    gMbGameInfoSendCallback = 0;
    MBi_ClearSendStatus();
}
