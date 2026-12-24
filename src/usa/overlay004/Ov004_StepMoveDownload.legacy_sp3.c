#include "ov004_wifi.h"

/* Step the sending side of the wireless program download. Follows the sender's own state, watches
 * which consoles are in each stage, and once the sender has stopped, moves on to the data share. */
void Ov004_StepMoveDownload(void) {
    switch (Ov004_GetMbState()) {
    case 1:
        Ov004_StartMb(&gOv004_MoveWork->game, gOv004_MoveWork->channel);
        break;
    case 2:
        if (Ov004_GetMbChildBitmap(2)) {
            gOv004_MoveWork->state = 5;
        } else if (Ov004_GetMbChildBitmap(3) || Ov004_GetMbChildBitmap(4)) {
            gOv004_MoveWork->state = 6;
        } else if (gOv004_MoveWork->state == 5) {
            if (!Ov004_GetMbChildBitmap(2)) {
                gOv004_MoveWork->state = 0xd;
            }
        }
        break;
    case 3:
        if (Ov004_AreMbChildrenBootable()) {
            Ov004_BootMbChildren();
        } else if (gOv004_MoveWork->state == 6 || gOv004_MoveWork->state == 7) {
            if (!Ov004_GetMbChildBitmap(3)) {
                gOv004_MoveWork->state = 0x12;
            }
        }
        break;
    case 5:
        gOv004_MoveWork->state = 7;
        break;
    case 7:
        Ov004_CancelMb();
        gOv004_MoveWork->state = 1;
        break;
    case 0:
        switch (Ov004_GetWhState()) {
        case 3:
            break;
        case 1:
            Ov004_EndWh();
            break;
        case 0:
            gOv004_MoveWork->state = 0x1f;
            break;
        default:
            gOv004_MoveWork->state = 0x1f;
            break;
        }
        break;
    }
}
