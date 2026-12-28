#include "../game/card_service.h"

int CARD_GetBackupSectorSize(void) {
    return gCartridgeState.request->sectorSize;
}
