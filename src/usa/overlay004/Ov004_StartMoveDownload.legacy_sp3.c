#include "ov004_wifi.h"

void Ov004_StartMoveDownload(void) {
    Ov004_InitMb(gOv004_MoveWork->game.gameId, gOv004_MoveWork->groupId);
}
