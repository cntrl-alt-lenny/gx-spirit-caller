typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned short u16;
typedef unsigned char u8;
#include "../game/dwc_session.h"

extern u8 gDwcBackupWifiInfo[];
extern u8 data_0219d9a2[];
extern u8 data_0219d9a8[];
extern void func_02094688(const void *, void *, u32);

u8 *DWCi_BACKUPlConvWifiInfo(DwcConsoleId *p) {
    union {
        u64 wide;
        struct {
            u32 lo, hi;
        } words;
    } temp;
    u32 lo = (u32)p->newUserId;
    u32 hi = (u32)(p->newUserId >> 32);

    temp.words.hi = hi;
    temp.words.lo = lo;
    func_02094688(p, gDwcBackupWifiInfo, 5);
    gDwcBackupWifiInfo[5] = (((u32)(p->userId >> 32) >> 8) & 7) | ((temp.wide & 31) << 3);
    temp.wide >>= 5;
    func_02094688(&temp, data_0219d9a2, 4);
    gDwcBackupWifiInfo[10] = ((u32)(temp.wide >> 32) & 63) | ((p->passwd & 3) << 6);
    gDwcBackupWifiInfo[11] = p->passwd >> 2;
    func_02094688(&p->unk12, data_0219d9a8, 2);
    return gDwcBackupWifiInfo;
}
