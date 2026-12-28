#include "ov004_wifi_task.h"

/* Goes on when a search has ended. Returns 1 if it did. */
int Ov004_CheckMatching(WifiTask *task) {
    int flag;

    flag = IsDialogOpen();
    if (flag == 0) {
        if (Wifi_CancelMatch(Wifi_GetSession()) != 0) {
            return 0;
        }
    }
    if (task->isMatching == 0) {
        return 0;
    }
    flag = (Wifi_GetSession()->flags & SESSION_MATCH_ENDED) ? 1 : 0;
    if (flag == 1) {
        flag = (Wifi_GetSession()->flags & SESSION_MATCH_FOUND) ? 1 : 0;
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
