#include "game/download_play.h"

void MB_InitSendGameInfoStatus(void) {
    data_021a9850.first = 0;
    data_021a9850.current = 0;
    data_021a9850.state = MB_INFO_IDLE;
    gMbGameInfoSendCallback = 0;
    MBi_ClearSendStatus();
}
