#pragma thumb on
#include "ov004_warp.h"

static inline void Report(int message) {
    if (gOv004_WarpWcmHandler != 0) {
        gOv004_WarpWcmHandler(message, 0);
    }
}

static inline void Failed(void) {
    gOv004_WarpDriverState = DRIVER_IDLE;
    Report(DRIVER_MESSAGE_REQUEST_FAILED);
}

static inline void StartScan(void) {
    if (WCM_SearchAsync(gOv004_WarpScanBssid, gOv004_WarpScanName, gOv004_WarpScanMode) !=
        WCM_RESULT_STARTED) {
        Failed();
    }
}

static inline void StartJoin(void) {
    if (WCM_ConnectAsync((struct WcmBssDesc *)gOv004_WarpJoinDesc, gOv004_WarpJoinKey,
                         gOv004_WarpJoinMode) != WCM_RESULT_STARTED) {
        Failed();
    }
}

static inline void StartCleanup(void) {
    if (WCM_CleanupAsync() != WCM_RESULT_STARTED) {
        Failed();
    }
}

/* The wireless manager's answer: which request it is for, then the result. Moves
 * the state on, starts the request that was waiting and tells the handler. */
void Ov004_HandleWarpWcmAnswer(void *event) {
    s16 *answer = event;
    if (answer == 0) {
        return;
    }
    switch (answer[0]) {
    case WCM_NOTICE_STARTUP:
        if (answer[1] == WCM_RESULT_OK) {
            if (gOv004_WarpDriverState == DRIVER_BECOMING_IDLE) {
                gOv004_WarpDriverState = DRIVER_IDLE;
                Report(DRIVER_MESSAGE_STARTED);
            } else if (gOv004_WarpDriverState == DRIVER_STARTING_SCAN) {
                StartScan();
            } else if (gOv004_WarpDriverState == DRIVER_JOINING) {
                StartJoin();
            }
        } else {
            gOv004_WarpDriverState = DRIVER_READY;
            Report(DRIVER_MESSAGE_REQUEST_FAILED);
        }
        break;
    case WCM_NOTICE_BEGIN_SEARCH:
        if (answer[1] == WCM_RESULT_OK) {
            if (gOv004_WarpDriverState == DRIVER_STARTING_SCAN) {
                gOv004_WarpDriverState = DRIVER_SCANNING;
                Report(DRIVER_MESSAGE_SCAN_STARTED);
            }
        } else {
            gOv004_WarpDriverState = DRIVER_IDLE;
            Report(DRIVER_MESSAGE_SCAN_FAILED);
        }
        break;
    case WCM_NOTICE_CONNECT:
        if (answer[1] == WCM_RESULT_OK) {
            if (gOv004_WarpDriverState == DRIVER_JOINING) {
                gOv004_WarpDriverState = DRIVER_JOINED;
                Report(DRIVER_MESSAGE_JOINED);
            }
        } else {
            gOv004_WarpDriverState = DRIVER_IDLE;
            Report(DRIVER_MESSAGE_JOIN_FAILED);
        }
        break;
    case WCM_NOTICE_END_SEARCH:
        if (answer[1] == WCM_RESULT_OK) {
            if (gOv004_WarpDriverState == DRIVER_BECOMING_IDLE) {
                gOv004_WarpDriverState = DRIVER_IDLE;
                Report(DRIVER_MESSAGE_SCAN_ENDED);
            } else if (gOv004_WarpDriverState == DRIVER_STARTING_SCAN) {
                StartScan();
            } else if (gOv004_WarpDriverState == DRIVER_ENDING) {
                StartCleanup();
            } else if (gOv004_WarpDriverState == DRIVER_JOINING) {
                StartJoin();
            }
        } else {
            gOv004_WarpDriverState = DRIVER_IDLE;
            Report(DRIVER_MESSAGE_SCAN_NOT_ENDED);
        }
        break;
    case WCM_NOTICE_DISCONNECT:
        if (answer[1] == WCM_RESULT_OK) {
            if (gOv004_WarpDriverState == DRIVER_BECOMING_IDLE) {
                gOv004_WarpDriverState = DRIVER_IDLE;
                Report(DRIVER_MESSAGE_LEFT);
            } else if (gOv004_WarpDriverState == DRIVER_STARTING_SCAN) {
                StartScan();
            } else if (gOv004_WarpDriverState == DRIVER_ENDING) {
                StartCleanup();
            } else if (gOv004_WarpDriverState == DRIVER_JOINING) {
                StartJoin();
            } else if (gOv004_WarpDriverState == DRIVER_JOINED) {
                gOv004_WarpDriverState = DRIVER_IDLE;
            }
        } else {
            gOv004_WarpDriverState = DRIVER_IDLE;
            Report(DRIVER_MESSAGE_NOT_LEFT);
        }
        break;
    case WCM_NOTICE_CLEANUP:
        if (answer[1] == WCM_RESULT_OK) {
            if (gOv004_WarpDriverState == DRIVER_ENDING) {
                WCM_Finish();
                gOv004_WarpDriverState = DRIVER_OFF;
                Report(DRIVER_MESSAGE_CLOSED);
            }
        } else {
            Failed();
        }
        break;
    case WCM_NOTICE_FOUND:
        if (gOv004_WarpDriverState == DRIVER_SCANNING) {
            Report(DRIVER_MESSAGE_FOUND);
        }
        break;
    case WCM_NOTICE_SCAN_ROUND:
        Report(DRIVER_MESSAGE_SCAN_ROUND);
        break;
    case WCM_NOTICE_TERMINATE:
        gOv004_WarpDriverState = DRIVER_OFF;
        Report(DRIVER_MESSAGE_TERMINATED);
        break;
    default:
        Report(DRIVER_MESSAGE_UNKNOWN);
        break;
    }
}
