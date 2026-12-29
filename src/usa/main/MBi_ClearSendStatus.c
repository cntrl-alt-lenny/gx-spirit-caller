#include "../game/download_play.h"

void MBi_ClearSendStatus(void) {
    gMbGameInfoSendStatus.unk0d = 0;
    gMbGameInfoSendStatus.version = 0;
    gMbGameInfoSendStatus.fragmentIndex = 0;
    gMbGameInfoSendStatus.fragmentCount = 0;
    gMbGameInfoSendStatus.serial = 0;
}
