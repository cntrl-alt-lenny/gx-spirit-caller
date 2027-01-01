#include "ov004_wifi.h"

/* Measures the channels as soon as the radio is idle, and takes a quiet one. */
void Ov004_StepMoveChannelSearch(void) {
    switch (Ov004_GetWhState()) {
    case RADIO_IDLE:
        Ov004_StartWhChannelSearch();
        break;
    case RADIO_MEASURED:
        gOv004_MoveWork->channel = Ov004_ChooseWhQuietChannel();
        gOv004_MoveWork->attempts = 0;
        gOv004_MoveWork->state = MOVE_LINK_OFFER;
        break;
    case RADIO_STOPPED:
        gOv004_MoveWork->attempts = 0;
        gOv004_MoveWork->state = MOVE_LINK_OFFER;
        break;
    case RADIO_FAILED:
        Ov004_ResetWh();
        break;
    case RADIO_WAITING:
        break;
    default:
        OS_HaltForever();
        break;
    }
}
