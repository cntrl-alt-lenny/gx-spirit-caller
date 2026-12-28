#include "../game/dwc_session.h"

extern char gDwcBackupWifiInfo[];
extern char gDwcBackupWifiInfo_PackedTempUserId[];
extern char gDwcBackupWifiInfo_PackedPassword[];
extern char data_0219d9a8[];

/* The two 43-bit IDs and the 10-bit password share the first twelve bytes. */
void DWCi_BM_GetWiFiInfo(DwcConsoleId *id) {
    func_02094688(gDwcBackupWifiInfo, id, 6);
    id->userId &= 0x7ffffffffffULL;
    func_02094688(gDwcBackupWifiInfo_PackedTempUserId, &id->newUserId, 6);
    id->newUserId >>= 3;
    id->newUserId &= 0x7ffffffffffULL;
    func_02094688(gDwcBackupWifiInfo_PackedPassword, &id->passwd, 2);
    id->passwd >>= 6;
    id->passwd &= 0x3ff;
    func_02094688(data_0219d9a8, &id->unk12, 2);
}
