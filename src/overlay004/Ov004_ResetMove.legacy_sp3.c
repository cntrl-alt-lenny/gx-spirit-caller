#include "game/wireless_library.h"
#include "ov004_wifi.h"

void Ov004_ResetMove(void) {
    Ov004_SetWhGameId(gOv004_MoveWork->game.gameId);
    gOv004_MoveWork->state = MOVE_LINK_START;
    gOv004_MoveWork->groupId = WM_GetNextTgid();
    MI_CpuCopyBytes(gOv004_MoveWork->packets, gOv004_MoveWork->myInfo, 0x40);
    gOv004_MoveWork->connected = 0;
    gOv004_MoveWork->retries = 0;
    gOv004_MoveWork->groupId++;
}
