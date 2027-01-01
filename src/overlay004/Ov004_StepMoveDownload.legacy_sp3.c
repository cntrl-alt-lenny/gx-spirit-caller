#include "ov004_wifi.h"

/* Step the sending side of the wireless program download. Follows the sender's own state, watches
 * which consoles are in each stage, and once the sender has stopped, moves on to the data share. */
void Ov004_StepMoveDownload(void) {
    switch (Ov004_GetMbState()) {
    case DOWNLOAD_READY:
        Ov004_StartMb(&gOv004_MoveWork->game, gOv004_MoveWork->channel);
        break;
    case DOWNLOAD_OFFERED:
        if (Ov004_GetMbChildBitmap(BITMAP_ACCEPTED)) {
            gOv004_MoveWork->state = MOVE_LINK_FOUND;
        } else if (Ov004_GetMbChildBitmap(BITMAP_DOWNLOADING) ||
                   Ov004_GetMbChildBitmap(BITMAP_READY)) {
            gOv004_MoveWork->state = MOVE_LINK_DOWNLOADING;
        } else if (gOv004_MoveWork->state == MOVE_LINK_FOUND) {
            if (!Ov004_GetMbChildBitmap(BITMAP_ACCEPTED)) {
                gOv004_MoveWork->state = MOVE_LINK_LEFT;
            }
        }
        break;
    case DOWNLOAD_RUNNING:
        if (Ov004_AreMbChildrenBootable()) {
            Ov004_BootMbChildren();
        } else if (gOv004_MoveWork->state == MOVE_LINK_DOWNLOADING ||
                   gOv004_MoveWork->state == MOVE_LINK_DOWNLOADED) {
            if (!Ov004_GetMbChildBitmap(BITMAP_DOWNLOADING)) {
                gOv004_MoveWork->state = MOVE_LINK_DOWNLOAD_LOST;
            }
        }
        break;
    case DOWNLOAD_DONE:
        gOv004_MoveWork->state = MOVE_LINK_DOWNLOADED;
        break;
    case DOWNLOAD_FAILED:
        Ov004_CancelMb();
        gOv004_MoveWork->state = MOVE_LINK_START;
        break;
    case DOWNLOAD_OFF:
        switch (Ov004_GetWhState()) {
        case RADIO_WAITING:
            break;
        case RADIO_IDLE:
            Ov004_EndWh();
            break;
        case RADIO_STOPPED:
            gOv004_MoveWork->state = MOVE_LINK_UNKNOWN;
            break;
        default:
            gOv004_MoveWork->state = MOVE_LINK_UNKNOWN;
            break;
        }
        break;
    }
}
