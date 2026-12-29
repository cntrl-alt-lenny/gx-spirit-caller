#include "../game/dwc_session.h"

extern char gDwcBackupWifiInfo[];
extern char gDwcBackupWifiInfo_PackedTempUserId[];
extern char gDwcBackupWifiInfo_PackedPassword[];
extern char gDwcBackupWifiInfo_TempUserIdSeed[];

/* The two 43-bit IDs and the 10-bit password share the first twelve bytes. */
void DWCi_BM_GetWiFiInfo(DwcConsoleId *id) {
    MI_CpuCopyBytes(gDwcBackupWifiInfo, id, 6);
    id->userId &= 0x7ffffffffffULL;
    MI_CpuCopyBytes(gDwcBackupWifiInfo_PackedTempUserId, &id->newUserId, 6);
    id->newUserId >>= 3;
    id->newUserId &= 0x7ffffffffffULL;
    MI_CpuCopyBytes(gDwcBackupWifiInfo_PackedPassword, &id->passwd, 2);
    id->passwd >>= 6;
    id->passwd &= 0x3ff;
    MI_CpuCopyBytes(gDwcBackupWifiInfo_TempUserIdSeed, &id->unk12, 2);
}
