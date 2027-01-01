#include "../game/dwc_backup.h"

extern void BuildInfo_IgnoreLibraryTag(void *unused);
struct DwcSettingsWork;

int Dwc_InitLibrary(void *self) {
    int flag = 0;
    int x;

    BuildInfo_IgnoreLibraryTag((void *)0x02000b8c);

    x = DWC_BM_Init(self);
    if (DWC_Auth_CheckWiFiIDNeedCreate() != 0) {
        DWCi_AUTH_MakeWiFiID(self);
        flag = 1;
    }

    if (x < 0) {
        return flag ? 2 : 3;
    }
    return flag ? 1 : 0;
}
