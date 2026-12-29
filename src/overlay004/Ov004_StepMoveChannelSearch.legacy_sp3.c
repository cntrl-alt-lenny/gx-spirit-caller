#include "ov004_wifi.h"

void Ov004_StepMoveChannelSearch(void) {
    switch (Ov004_GetWhState()) {
    case 1:
        Ov004_StartWhChannelSearch();
        break;
    case 7:
        gOv004_MoveWork->channel = Ov004_ChooseWhQuietChannel();
        gOv004_MoveWork->attempts = 0;
        gOv004_MoveWork->state = 3;
        break;
    case 0:
        gOv004_MoveWork->attempts = 0;
        gOv004_MoveWork->state = 3;
        break;
    case 9:
        Ov004_ResetWh();
        break;
    case 3:
        break;
    default:
        OS_HaltForever();
        break;
    }
}
