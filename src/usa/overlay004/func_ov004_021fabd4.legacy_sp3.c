/* func_ov004_021fabd4: parent-side multiboot state callback. Tracks each
 * child's progress in the per-stage bitmaps and drives the parent state. */

#include "ov004_wifi.h"

typedef struct {
    u16 errcode;
} ErrorInfo;

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern char *func_020a1cac(unsigned int aid);

static inline void AddBitmap(u16 *bitmap, u16 aid) {
    int saved = OS_DisableIrq();
    *bitmap |= 1 << aid;
    OS_RestoreIrq(saved);
}

static inline void CopyMacAddress(const u8 *src, u8 *dst) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
}

static inline void RemoveChild(u16 aid) {
    u16 mask = ~(1 << aid);
    int saved = OS_DisableIrq();
    data_ov004_022939e8->status.connectBmp &= mask;
    data_ov004_022939e8->status.requestBmp &= mask;
    data_ov004_022939e8->status.entryBmp &= mask;
    data_ov004_022939e8->status.downloadBmp &= mask;
    data_ov004_022939e8->status.bootableBmp &= mask;
    data_ov004_022939e8->status.rebootBmp &= mask;
    OS_RestoreIrq(saved);
}

void func_ov004_021fabd4(u16 aid, u32 status, void *arg) {
    switch (status) {
    case 1:
        break;

    case 2:
        if (func_ov004_021fabac() != 2) {
            break;
        }
        AddBitmap(&data_ov004_022939e8->status.connectBmp, aid);
        CopyMacAddress(((WMStartParentCallback *)arg)->macAddress,
                       data_ov004_022939e8->child[aid - 1].macAddress);
        data_ov004_022939e8->child[aid - 1].playerNo = aid;
        break;

    case 3:
        if (func_ov004_021faa84(aid) != 6) {
            RemoveChild(aid);
        }
        break;

    case 10: {
        char *user;

        if (func_ov004_021fabac() != 2) {
            func_ov004_021fb274(aid);
            break;
        }
        data_ov004_022939e8->status.requestBmp |= 1 << aid;
        func_ov004_021fb358(aid);
        user = func_020a1cac(aid);
        if (user != 0) {
            func_02094688(user, &data_ov004_022939e8->child[aid - 1].user, sizeof(ConsoleInfo));
        }
        break;
    }

    case 5:
        break;

    case 14:
        data_ov004_022939e8->status.requestBmp &= ~(1 << aid);
        data_ov004_022939e8->status.entryBmp |= 1 << aid;
        if (func_ov004_021fabac() == 3) {
            func_ov004_021fb190(aid);
        }
        break;

    case 4:
        break;

    case 6:
        break;

    case 7:
        data_ov004_022939e8->status.downloadBmp &= ~(1 << aid);
        data_ov004_022939e8->status.bootableBmp |= 1 << aid;
        break;

    case 8:
        break;

    case 9:
        data_ov004_022939e8->status.bootableBmp &= ~(1 << aid);
        data_ov004_022939e8->status.rebootBmp |= 1 << aid;
        if (data_ov004_022939e8->status.connectBmp == data_ov004_022939e8->status.rebootBmp) {
            func_020a38f8();
        }
        break;

    case 11:
        break;

    case 12:
        if (func_ov004_021fabac() == 4) {
            func_ov004_021fabc0(5);
        } else {
            func_ov004_021fabc0(0);
        }
        if (data_ov004_022939e8->segmentPtr != 0) {
            data_ov004_022939e8->segmentPtr = 0;
        }
        if (data_ov004_022939e8->commWorkPtr != 0) {
            data_ov004_022939e8->commWorkPtr = 0;
        }
        break;

    case 13:
        switch (((ErrorInfo *)arg)->errcode) {
        case 8:
            break;
        case 1:
        case 2:
        case 9:
            func_ov004_021fabc0(7);
            break;
        }
        break;

    default:
        func_02093b08();
        break;
    }
}
