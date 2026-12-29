typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned char u8;
#include "../game/dwc_session.h"

extern u8 gDwcBackupWifiInfo[];
extern u8 gDwcBackupWifiInfo_PackedTempUserIdBits5To36[];
extern u8 gDwcBackupWifiInfo_TempUserIdSeed[];

/* Byte 5 joins the two 43-bit IDs. Byte 10 also holds the first two password bits. */
u8 *DWCi_BACKUPlConvWifiInfo(DwcConsoleId *id) {
    union {
        u64 wide;
        struct {
            u32 lo, hi;
        } words;
    } packedId;
    u32 lo = (u32)id->newUserId;
    u32 hi = (u32)(id->newUserId >> 32);

    packedId.words.hi = hi;
    packedId.words.lo = lo;
    MI_CpuCopyBytes(id, gDwcBackupWifiInfo, 5);
    gDwcBackupWifiInfo[5] = (((u32)(id->userId >> 32) >> 8) & 7) | ((packedId.wide & 31) << 3);
    packedId.wide >>= 5;
    MI_CpuCopyBytes(&packedId, gDwcBackupWifiInfo_PackedTempUserIdBits5To36, 4);
    gDwcBackupWifiInfo[10] = ((u32)(packedId.wide >> 32) & 63) | ((id->passwd & 3) << 6);
    gDwcBackupWifiInfo[11] = id->passwd >> 2;
    MI_CpuCopyBytes(&id->unk12, gDwcBackupWifiInfo_TempUserIdSeed, 2);
    return gDwcBackupWifiInfo;
}
