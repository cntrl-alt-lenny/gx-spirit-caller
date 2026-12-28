#pragma thumb on
#include "ov004_warp.h"

static inline void Report(int message) {
    if (gOv004_WarpWcmHandler != 0) {
        gOv004_WarpWcmHandler(message, 0);
    }
}

/* A request failed. */
static inline void Failed(void) {
    gOv004_WarpDriverState = 3;
    Report(2);
}

static inline void StartScan(void) {
    if (WCM_SearchAsync(gOv004_WarpScanBssid, gOv004_WarpScanName, gOv004_WarpScanMode) != 3) {
        Failed();
    }
}

static inline void StartJoin(void) {
    if (WCM_ConnectAsync((struct WcmBssDesc *)gOv004_WarpJoinDesc, gOv004_WarpJoinKey,
                         gOv004_WarpJoinMode) != 3) {
        Failed();
    }
}

static inline void StartCleanup(void) {
    if (WCM_CleanupAsync() != 3) {
        Failed();
    }
}

/* The wireless manager's answer: which request it is for, then 0 for success. Moves
 * the state on, starts the request that was waiting and tells the handler. */
void Ov004_HandleWarpWcmAnswer(void *event) {
    s16 *answer = event;
    if (answer == 0) {
        return;
    }
    switch (answer[0]) {
    case 1:
        if (answer[1] == 0) {
            if (gOv004_WarpDriverState == 4) {
                gOv004_WarpDriverState = 3;
                Report(6);
            } else if (gOv004_WarpDriverState == 6) {
                StartScan();
            } else if (gOv004_WarpDriverState == 8) {
                StartJoin();
            }
        } else {
            gOv004_WarpDriverState = 1;
            Report(2);
        }
        break;
    case 3:
        if (answer[1] == 0) {
            if (gOv004_WarpDriverState == 6) {
                gOv004_WarpDriverState = 5;
                Report(8);
            }
        } else {
            gOv004_WarpDriverState = 3;
            Report(9);
        }
        break;
    case 5:
        if (answer[1] == 0) {
            if (gOv004_WarpDriverState == 8) {
                gOv004_WarpDriverState = 7;
                Report(12);
            }
        } else {
            gOv004_WarpDriverState = 3;
            Report(13);
        }
        break;
    case 4:
        if (answer[1] == 0) {
            if (gOv004_WarpDriverState == 4) {
                gOv004_WarpDriverState = 3;
                Report(10);
            } else if (gOv004_WarpDriverState == 6) {
                StartScan();
            } else if (gOv004_WarpDriverState == 2) {
                StartCleanup();
            } else if (gOv004_WarpDriverState == 8) {
                StartJoin();
            }
        } else {
            gOv004_WarpDriverState = 3;
            Report(11);
        }
        break;
    case 6:
        if (answer[1] == 0) {
            if (gOv004_WarpDriverState == 4) {
                gOv004_WarpDriverState = 3;
                Report(14);
            } else if (gOv004_WarpDriverState == 6) {
                StartScan();
            } else if (gOv004_WarpDriverState == 2) {
                StartCleanup();
            } else if (gOv004_WarpDriverState == 8) {
                StartJoin();
            } else if (gOv004_WarpDriverState == 7) {
                gOv004_WarpDriverState = 3;
            }
        } else {
            gOv004_WarpDriverState = 3;
            Report(15);
        }
        break;
    case 2:
        if (answer[1] == 0) {
            if (gOv004_WarpDriverState == 2) {
                WCM_Finish();
                gOv004_WarpDriverState = 0;
                Report(20);
            }
        } else {
            Failed();
        }
        break;
    case 7:
        if (gOv004_WarpDriverState == 5) {
            Report(5);
        }
        break;
    case 8:
        Report(4);
        break;
    case 9:
        gOv004_WarpDriverState = 0;
        Report(3);
        break;
    default:
        Report(1);
        break;
    }
}
