#include "ov004_wifi_task.h"

extern const char gOv004_FriendCodeFormat[];

void Ov004_FormatFriendCode(WifiTask *task) {
    u32 parts[3];

    if (TakeIsNew(task) != 0) {
        Ov004_SplitFriendCode(parts, Wifi_GetFriendCode(Wifi_GetSession()));
        OS_SNPrintf(task->text, sizeof(task->text), gOv004_FriendCodeFormat, parts[0], parts[1],
                    parts[2]);
    }
    SetState(task, WIFI_SEARCH_MENU);
}
