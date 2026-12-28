#include "../game/download_play.h"

void MB_InitSendGameInfoStatus(void) {
    data_021a9770.first = 0;
    data_021a9770.current = 0;
    data_021a9770.state = MB_INFO_IDLE;
    gMbGameInfoSendCallback = 0;
    MBi_ClearSendStatus();
}
