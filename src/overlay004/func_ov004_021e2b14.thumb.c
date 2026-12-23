#pragma thumb on
#include "ov004_warp.h"

static inline void Report(int message) {
    if (data_ov004_02292610 != 0) data_ov004_02292610(message, 0);
}

/* A request failed. */
static inline void Failed(void) {
    data_ov004_022925bc = 3;
    Report(2);
}

static inline void StartScan(void) {
    if (WCM_SearchAsync(data_ov004_022925d4, data_ov004_022925d8, data_ov004_022925f0) != 3) Failed();
}

static inline void StartJoin(void) {
    if (WCM_ConnectAsync(data_ov004_022925dc, data_ov004_022925b8, data_ov004_022925e8) != 3) Failed();
}

static inline void StartCleanup(void) {
    if (WCM_CleanupAsync() != 3) Failed();
}

/* The wireless manager's answer: which request it is for, then 0 for success. Moves
 * the state on, starts the request that was waiting and tells the handler. */
void func_ov004_021e2b14(s16 *answer) {
    if (answer == 0) return;
    switch (answer[0]) {
    case 1:
        if (answer[1] == 0) {
            if (data_ov004_022925bc == 4) {
                data_ov004_022925bc = 3;
                Report(6);
            } else if (data_ov004_022925bc == 6) {
                StartScan();
            } else if (data_ov004_022925bc == 8) {
                StartJoin();
            }
        } else {
            data_ov004_022925bc = 1;
            Report(2);
        }
        break;
    case 3:
        if (answer[1] == 0) {
            if (data_ov004_022925bc == 6) {
                data_ov004_022925bc = 5;
                Report(8);
            }
        } else {
            data_ov004_022925bc = 3;
            Report(9);
        }
        break;
    case 5:
        if (answer[1] == 0) {
            if (data_ov004_022925bc == 8) {
                data_ov004_022925bc = 7;
                Report(12);
            }
        } else {
            data_ov004_022925bc = 3;
            Report(13);
        }
        break;
    case 4:
        if (answer[1] == 0) {
            if (data_ov004_022925bc == 4) {
                data_ov004_022925bc = 3;
                Report(10);
            } else if (data_ov004_022925bc == 6) {
                StartScan();
            } else if (data_ov004_022925bc == 2) {
                StartCleanup();
            } else if (data_ov004_022925bc == 8) {
                StartJoin();
            }
        } else {
            data_ov004_022925bc = 3;
            Report(11);
        }
        break;
    case 6:
        if (answer[1] == 0) {
            if (data_ov004_022925bc == 4) {
                data_ov004_022925bc = 3;
                Report(14);
            } else if (data_ov004_022925bc == 6) {
                StartScan();
            } else if (data_ov004_022925bc == 2) {
                StartCleanup();
            } else if (data_ov004_022925bc == 8) {
                StartJoin();
            } else if (data_ov004_022925bc == 7) {
                data_ov004_022925bc = 3;
            }
        } else {
            data_ov004_022925bc = 3;
            Report(15);
        }
        break;
    case 2:
        if (answer[1] == 0) {
            if (data_ov004_022925bc == 2) {
                WCM_Finish();
                data_ov004_022925bc = 0;
                Report(20);
            }
        } else {
            Failed();
        }
        break;
    case 7:
        if (data_ov004_022925bc == 5) Report(5);
        break;
    case 8:
        Report(4);
        break;
    case 9:
        data_ov004_022925bc = 0;
        Report(3);
        break;
    default:
        Report(1);
        break;
    }
}
