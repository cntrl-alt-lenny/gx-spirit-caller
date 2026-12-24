#include "ov004_wifi.h"

void Ov004_StepMove(void) {
    switch (gOv004_MoveWork->state) {
    case 0:
        break;
    case 1:
        if (gOv004_MoveWork->request == 1) {
            gOv004_MoveWork->request = 0;
            Ov004_StartMove();
        } else if (gOv004_MoveWork->request == 2) {
            gOv004_MoveWork->request = 0;
            gOv004_MoveWork->state = 34;
        }
        break;
    case 2:
        Ov004_StepMoveChannelSearch();
        break;
    case 3:
        Ov004_StartMoveDownload();
        gOv004_MoveWork->state = 4;
        break;
    case 4:
        gOv004_MoveWork->attempts++;
        Ov004_StepMoveDownload();
        break;
    case 5:
    case 6:
        Ov004_StepMoveDownload();
        break;
    case 7:
        Ov004_StartMoveExchange();
        break;
    case 8:
    case 9:
    case 10:
        Ov004_StepMoveExchange();
        break;
    case 11:
        Ov004_SetMoveSent();
        break;
    case 16:
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = 17;
        break;
    case 17:
        if (gOv004_MoveWork->timer++ > 30) {
            Ov004_EndMoveWireless();
        }
        break;
    case 18:
        func_020a38f8();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = 22;
        break;
    case 19:
        if (gOv004_MoveWork->timer++ > 30) {
            if (Ov004_GetWhState() == 1) {
                Ov004_EndWh();
                gOv004_MoveWork->state = 20;
            }
        }
        break;
    case 21:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = 22;
        break;
    case 22:
        if (gOv004_MoveWork->timer++ > 30) {
            if (Ov004_GetWhState() == 1) {
                Ov004_EndWh();
                gOv004_MoveWork->state = 23;
            }
        }
        break;
    case 24:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = 25;
        break;
    case 25:
        if (gOv004_MoveWork->timer++ > 30) {
            if (Ov004_GetWhState() == 1) {
                Ov004_EndWh();
                gOv004_MoveWork->state = 26;
            }
        }
        break;
    case 27:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = 28;
        break;
    case 28:
        if (gOv004_MoveWork->timer++ > 30) {
            if (Ov004_GetWhState() == 1) {
                Ov004_EndWh();
                gOv004_MoveWork->state = 29;
            } else if (gOv004_MoveWork->timer % 30 == 1 && gOv004_MoveWork->timer > 55) {
                Ov004_FinalizeWh();
            }
        }
        break;
    case 32:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = 33;
        break;
    case 33:
        if (gOv004_MoveWork->timer++ > 30) {
            if (Ov004_GetWhState() == 1) {
                Ov004_EndWh();
                gOv004_MoveWork->state = 34;
            }
        }
        break;
    case 30:
        Ov004_FinalizeWh();
        break;
    case 34:
        break;
    }
}
