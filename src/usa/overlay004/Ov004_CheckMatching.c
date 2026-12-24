/* USA: the session flags are at 0xeac, eight bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

/* Goes on when a search has ended. Returns 1 if it did. */
int Ov004_CheckMatching(WifiTask *task) {
    int flag;

    flag = IsDialogOpen();
    if (flag == 0) {
        if (func_020337ac(func_02032638()) != 0) {
            return 0;
        }
    }
    if (task->isMatching == 0) {
        return 0;
    }
    flag = (func_02032638()->flags & SESSION_MATCH_ENDED) ? 1 : 0;
    if (flag == 1) {
        flag = (func_02032638()->flags & SESSION_MATCH_FOUND) ? 1 : 0;
        if (flag == 1) {
            SetState(task, WIFI_EXCHANGE);
            return 1;
        } else {
            SetState(task, WIFI_CANCELLED);
            return 1;
        }
    }
    return 0;
}
