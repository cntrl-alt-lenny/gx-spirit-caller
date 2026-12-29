#include "ov004_wifi_task.h"

/* The task's check. Returns no value; the result counts only with flag 0x8000. */
int Ov004_EndWifiTask(TaskNode *node) {
    if (Wifi_GetSession() != 0) {
        Wifi_SetLoginCallback(Wifi_GetSession(), 0);
        Wifi_SetValueCallback(Wifi_GetSession(), 0);
        Wifi_SetRatingCallback(Wifi_GetSession(), 0);
    }
    Ov004_SetWifiTask(0);
}
