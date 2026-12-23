#pragma thumb on
#include "ov004_warp.h"

static inline void Report(int message) {
    if (data_ov004_022923b0 != 0) data_ov004_022923b0(message, 0);
}

/* A request failed. */
static inline void Failed(void) {
    data_ov004_0229235c = 3;
    Report(2);
}

static inline void StartScan(void) {
    if (WCM_SearchAsync(data_ov004_02292374, data_ov004_02292378, data_ov004_02292390) != 3) Failed();
}

static inline void StartJoin(void) {
    if (WCM_ConnectAsync(data_ov004_0229237c, data_ov004_02292358, data_ov004_02292388) != 3) Failed();
}

static inline void StartCleanup(void) {
    if (WCM_CleanupAsync() != 3) Failed();
}

/* The wireless manager's answer: which request it is for, then 0 for success. Moves
 * the state on, starts the request that was waiting and tells the handler. */
void func_ov004_021e2900(s16 *answer) {
    if (answer == 0) return;
    switch (answer[0]) {
    case 1:
        if (answer[1] == 0) {
            if (data_ov004_0229235c == 4) {
                data_ov004_0229235c = 3;
                Report(6);
            } else if (data_ov004_0229235c == 6) {
                StartScan();
            } else if (data_ov004_0229235c == 8) {
                StartJoin();
            }
        } else {
            data_ov004_0229235c = 1;
            Report(2);
        }
        break;
    case 3:
        if (answer[1] == 0) {
            if (data_ov004_0229235c == 6) {
                data_ov004_0229235c = 5;
                Report(8);
            }
        } else {
            data_ov004_0229235c = 3;
            Report(9);
        }
        break;
    case 5:
        if (answer[1] == 0) {
            if (data_ov004_0229235c == 8) {
                data_ov004_0229235c = 7;
                Report(12);
            }
        } else {
            data_ov004_0229235c = 3;
            Report(13);
        }
        break;
    case 4:
        if (answer[1] == 0) {
            if (data_ov004_0229235c == 4) {
                data_ov004_0229235c = 3;
                Report(10);
            } else if (data_ov004_0229235c == 6) {
                StartScan();
            } else if (data_ov004_0229235c == 2) {
                StartCleanup();
            } else if (data_ov004_0229235c == 8) {
                StartJoin();
            }
        } else {
            data_ov004_0229235c = 3;
            Report(11);
        }
        break;
    case 6:
        if (answer[1] == 0) {
            if (data_ov004_0229235c == 4) {
                data_ov004_0229235c = 3;
                Report(14);
            } else if (data_ov004_0229235c == 6) {
                StartScan();
            } else if (data_ov004_0229235c == 2) {
                StartCleanup();
            } else if (data_ov004_0229235c == 8) {
                StartJoin();
            } else if (data_ov004_0229235c == 7) {
                data_ov004_0229235c = 3;
            }
        } else {
            data_ov004_0229235c = 3;
            Report(15);
        }
        break;
    case 2:
        if (answer[1] == 0) {
            if (data_ov004_0229235c == 2) {
                WCM_Finish();
                data_ov004_0229235c = 0;
                Report(20);
            }
        } else {
            Failed();
        }
        break;
    case 7:
        if (data_ov004_0229235c == 5) Report(5);
        break;
    case 8:
        Report(4);
        break;
    case 9:
        data_ov004_0229235c = 0;
        Report(3);
        break;
    default:
        Report(1);
        break;
    }
}
