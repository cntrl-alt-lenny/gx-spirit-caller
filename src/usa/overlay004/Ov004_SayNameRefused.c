/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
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
    func_02033438(func_02032638());
    SetState(task, WIFI_DISCONNECT);
}
