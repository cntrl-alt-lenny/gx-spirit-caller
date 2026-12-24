#include "ov004_wifi.h"

extern u8 gOv004_AccessPointSearchResult;
extern u16 gOv004_AccessPointSearchFrames;

void Ov004_CheckAccessPointSearch(void) {
    Network *list;
    int count;
    int i;

    gOv004_AccessPointSearchFrames++;
    if (gOv004_AccessPointSearchFrames < 300) {
        return;
    }
    Ov004_StopSound();
    count = Ov004_GetNetworks(&list);
    if (count == 0) {
        gOv004_AccessPointSearchResult = 2;
        Ov004_OpenSetupDialog(MSG_NO_ACCESS_POINT_IN_RANGE, 1, 1, -1, 0);
        Ov004_PlaySound(UI_SOUND_FAILURE);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleAccessPointSearchDialogAnswer);
        return;
    }
    for (i = 0; i < count; i++) {
        if (list[i].security != 2) {
            break;
        }
    }
    if (i == count) {
        gOv004_AccessPointSearchResult = 3;
        Ov004_OpenSetupDialog(MSG_SECURITY_NOT_SUPPORTED, 1, 1, -1, 0);
        Ov004_PlaySound(UI_SOUND_FAILURE);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleAccessPointSearchDialogAnswer);
        return;
    }
    gOv004_AccessPointSearchResult = 1;
    Ov004_PlaySound(UI_SOUND_SAVE);
    Ov004_SetScreen(Ov004_CloseAccessPointSearch);
}
