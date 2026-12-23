#pragma thumb on
#include "ov004_aoss.h"

static inline void Report(int message) {
    if (data_ov004_0229255c != 0) data_ov004_0229255c(message, 0);
}

/* A request failed. */
static inline void Failed(void) {
    data_ov004_02292558 = 3;
    Report(2);
}

static inline void StartScan(void) {
    if (WCM_SearchAsync(data_ov004_02292550, data_ov004_02292554, data_ov004_02292544) != 3) Failed();
}

static inline void StartJoin(void) {
    if (WCM_ConnectAsync(data_ov004_02292560, data_ov004_02292564, data_ov004_0229254c) != 3) Failed();
}

static inline void StartCleanup(void) {
    if (WCM_CleanupAsync() != 3) Failed();
}

/* The wireless manager's answer: which request it is for, then 0 for success. Moves
 * the state on, starts the request that was waiting and tells the handler. */
void func_ov004_021ded68(s16 *answer) {
    if (answer == 0) return;
    switch (answer[0]) {
    case 1:
        if (answer[1] == 0) {
            if (data_ov004_02292558 == 4) {
                data_ov004_02292558 = 3;
                Report(6);
            } else if (data_ov004_02292558 == 6) {
                StartScan();
            } else if (data_ov004_02292558 == 8) {
                StartJoin();
            }
        } else {
            data_ov004_02292558 = 1;
            Report(2);
        }
        break;
    case 3:
        if (answer[1] == 0) {
            if (data_ov004_02292558 == 6) {
                data_ov004_02292558 = 5;
                Report(8);
            }
        } else {
            data_ov004_02292558 = 3;
            Report(9);
        }
        break;
    case 5:
        if (answer[1] == 0) {
            if (data_ov004_02292558 == 8) {
                data_ov004_02292558 = 7;
                Report(12);
            }
        } else {
            data_ov004_02292558 = 3;
            Report(13);
        }
        break;
    case 4:
        if (answer[1] == 0) {
            if (data_ov004_02292558 == 4) {
                data_ov004_02292558 = 3;
                Report(10);
            } else if (data_ov004_02292558 == 6) {
                StartScan();
            } else if (data_ov004_02292558 == 2) {
                StartCleanup();
            } else if (data_ov004_02292558 == 8) {
                StartJoin();
            }
        } else {
            data_ov004_02292558 = 3;
            Report(11);
        }
        break;
    case 6:
        if (answer[1] == 0) {
            if (data_ov004_02292558 == 4) {
                data_ov004_02292558 = 3;
                Report(14);
            } else if (data_ov004_02292558 == 6) {
                StartScan();
            } else if (data_ov004_02292558 == 2) {
                StartCleanup();
            } else if (data_ov004_02292558 == 8) {
                StartJoin();
            } else {
                data_ov004_02292558 = 3;
            }
        } else {
            data_ov004_02292558 = 3;
            Report(15);
        }
        break;
    case 2:
        if (answer[1] == 0) {
            if (data_ov004_02292558 == 2) {
                WCM_Finish();
                data_ov004_02292558 = 0;
                Report(20);
            }
        } else {
            Failed();
        }
        break;
    case 7:
        if (data_ov004_02292558 == 5) Report(5);
        break;
    default:
        Report(1);
        break;
    }
}
