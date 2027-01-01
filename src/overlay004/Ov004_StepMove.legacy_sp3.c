#include "ov004_wifi.h"

#define OFF_DELAY 30            /* frames until the radio is asked whether it can be ended */

/* One frame of the link to the other console: offers the program, sends it and exchanges the
 * settings with it. Each way out (cancel, break off, end, fail, close) turns the radio off,
 * waits and then ends it. */
void Ov004_StepMove(void) {
    switch (gOv004_MoveWork->state) {
    case 0:
        break;
    case MOVE_LINK_START:
        if (gOv004_MoveWork->request == MOVE_REQUEST_START) {
            gOv004_MoveWork->request = MOVE_REQUEST_NONE;
            Ov004_StartMove();
        } else if (gOv004_MoveWork->request == MOVE_REQUEST_CLOSE) {
            gOv004_MoveWork->request = MOVE_REQUEST_NONE;
            gOv004_MoveWork->state = MOVE_LINK_CLOSED;
        }
        break;
    case MOVE_LINK_CHANNEL:
        Ov004_StepMoveChannelSearch();
        break;
    case MOVE_LINK_OFFER:
        Ov004_StartMoveDownload();
        gOv004_MoveWork->state = MOVE_LINK_SEARCH;
        break;
    case MOVE_LINK_SEARCH:
        gOv004_MoveWork->attempts++;
        Ov004_StepMoveDownload();
        break;
    case MOVE_LINK_FOUND:
    case MOVE_LINK_DOWNLOADING:
        Ov004_StepMoveDownload();
        break;
    case MOVE_LINK_DOWNLOADED:
        Ov004_StartMoveExchange();
        break;
    case MOVE_LINK_JOINING:
    case MOVE_LINK_JOINED:
    case MOVE_LINK_SENDING:
        Ov004_StepMoveExchange();
        break;
    case MOVE_LINK_SENT:
        Ov004_SetMoveDone();
        break;
    case MOVE_LINK_CANCEL:
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = MOVE_LINK_CANCELLING;
        break;
    case MOVE_LINK_CANCELLING:
        if (gOv004_MoveWork->timer++ > OFF_DELAY) {
            Ov004_EndMoveWireless();
        }
        break;
    case MOVE_LINK_DOWNLOAD_LOST:
        Mb_EndParent();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = MOVE_LINK_BREAKING_OFF;
        break;
    case MOVE_LINK_STOPPING:
        if (gOv004_MoveWork->timer++ > OFF_DELAY) {
            if (Ov004_GetWhState() == RADIO_IDLE) {
                Ov004_EndWh();
                gOv004_MoveWork->state = MOVE_LINK_STOPPED;
            }
        }
        break;
    case MOVE_LINK_BREAK_OFF:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = MOVE_LINK_BREAKING_OFF;
        break;
    case MOVE_LINK_BREAKING_OFF:
        if (gOv004_MoveWork->timer++ > OFF_DELAY) {
            if (Ov004_GetWhState() == RADIO_IDLE) {
                Ov004_EndWh();
                gOv004_MoveWork->state = MOVE_LINK_BROKEN_OFF;
            }
        }
        break;
    case MOVE_LINK_END:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = MOVE_LINK_ENDING;
        break;
    case MOVE_LINK_ENDING:
        if (gOv004_MoveWork->timer++ > OFF_DELAY) {
            if (Ov004_GetWhState() == RADIO_IDLE) {
                Ov004_EndWh();
                gOv004_MoveWork->state = MOVE_LINK_ENDED;
            }
        }
        break;
    case MOVE_LINK_FAIL:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = MOVE_LINK_FAILING;
        break;
    case MOVE_LINK_FAILING:
        if (gOv004_MoveWork->timer++ > OFF_DELAY) {
            if (Ov004_GetWhState() == RADIO_IDLE) {
                Ov004_EndWh();
                gOv004_MoveWork->state = MOVE_LINK_FAILED;
            } else if (gOv004_MoveWork->timer % 30 == 1 && gOv004_MoveWork->timer > 55) {
                /* Still not idle: tried again every 30 frames. */
                Ov004_FinalizeWh();
            }
        }
        break;
    case MOVE_LINK_CLOSE:
        Ov004_FinalizeWh();
        gOv004_MoveWork->timer = 0;
        gOv004_MoveWork->state = MOVE_LINK_CLOSING;
        break;
    case MOVE_LINK_CLOSING:
        if (gOv004_MoveWork->timer++ > OFF_DELAY) {
            if (Ov004_GetWhState() == RADIO_IDLE) {
                Ov004_EndWh();
                gOv004_MoveWork->state = MOVE_LINK_CLOSED;
            }
        }
        break;
    case 30:                    /* nothing sets it */
        Ov004_FinalizeWh();
        break;
    case MOVE_LINK_CLOSED:
        break;
    }
}
