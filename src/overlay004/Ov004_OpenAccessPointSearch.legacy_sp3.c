#include "ov004_wifi.h"

extern u16 gOv004_AccessPointSearchFrames;
extern u8 gOv004_AccessPointSearchResult;

void Ov004_OpenAccessPointSearch(void) {
    gOv004_AccessPointSearchFrames = 0;
    gOv004_AccessPointSearchResult = 0;
    Ov004_LoadAccessPointSearch();
    Ov004_OpenTopMessage(MSG_SEARCHING, -1, 0);
    Ov004_ShowSlotSettingsTitle();
    Ov004_EnterStep(UI_STEP_3);
    Ov004_ShowMessage(MSG_SEARCHING);
    Ov004_ShowWaitIcon(0);
    Ov004_AllocNetworks();
    Ov004_StartNetworkScan();
    Ov004_PlaySound(UI_SOUND_SEARCH);
    Ov004_SetScreen(Ov004_FadeInAccessPointSearch);
}
