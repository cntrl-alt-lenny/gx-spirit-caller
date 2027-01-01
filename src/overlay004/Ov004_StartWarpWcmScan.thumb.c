#pragma thumb on
#include "ov004_warp.h"

/* Starts a scan, for one bssid or any and for one name or any. With the driver
 * idle, the bssid asked for is not gOv004_WarpScanBssid but the buffer: all 0xff,
 * the same bytes, when any will do. */
int Ov004_StartWarpWcmScan(const u8 *bssid, const u8 *name, int nameLength, u32 channels) {
    int i;
    int irq = OS_DisableIrq();

    gOv004_WarpScanMode = channels;
    gOv004_WarpScanBssid = gOv004_WarpScanBssidBuffer;
    if (bssid != 0) {
        for (i = 0; i < 6; i++) {
            gOv004_WarpScanBssidBuffer[i] = *bssid++;
        }
    } else {
        MI_CpuFill8(gOv004_WarpScanBssidBuffer, 0xff, 6);
        gOv004_WarpScanBssid = gWcmAnyBssid;
    }
    gOv004_WarpScanName = gOv004_WarpScanNameBuffer;
    if (name != 0 && nameLength > 0 && nameLength < 0x20) {
        for (i = 0; i < nameLength; i++) {
            gOv004_WarpScanNameBuffer[i] = *name++;
        }
        for (; i < 0x20; i++) {
            gOv004_WarpScanNameBuffer[i] = 0;
        }
    } else {
        MI_CpuFill8(gOv004_WarpScanNameBuffer, 0xff, 0x20);
        gOv004_WarpScanName = gWcmAnyNetworkName;
    }
    if (gOv004_WarpDriverState == DRIVER_IDLE) {
        if (WCM_SearchAsync(gOv004_WarpScanBssidBuffer, gOv004_WarpScanName,
                            gOv004_WarpScanMode) == WCM_RESULT_STARTED) {
            gOv004_WarpDriverState = DRIVER_STARTING_SCAN;
            OS_RestoreIrq(irq);
            return 1;
        }
    } else if (Ov004_StartWarpWcmTransition() == 1) {
        gOv004_WarpDriverState = DRIVER_STARTING_SCAN;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
