#include "ov004_wifi_task.h"

void Ov004_SayNameRefused(WifiTask *task) {
    if (TakeIsNew(task) != 0) {
        Ov004_OpenDialog(&gOv004_Dialog, Ov004_GetWifiText(0, WIFI_TEXT_NAME_REFUSED),
                         DIALOG_OK | DIALOG_SECOND_LOOK);
    }
    if (IsDialogOpen() != 0) {
        return;
    }
    gOv004_Scene.needsNewName = 1;
    func_02033488(func_0203268c());
    SetState(task, WIFI_DISCONNECT);
}
