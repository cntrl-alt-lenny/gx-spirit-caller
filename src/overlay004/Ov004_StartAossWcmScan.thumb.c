#pragma thumb on
#include "ov004_aoss.h"

/* Starts a scan, for one bssid or any and for one name or any. */
int Ov004_StartAossWcmScan(const u8 *bssid, const u8 *name, int nameLength, u32 channels) {
    int i;
    int irq = OS_DisableIrq();

    gOv004_AossScanMode = channels;
    if (bssid != 0) {
        for (i = 0; i < 6; i++) {
            gOv004_AossScanBssidBuffer[i] = *bssid++;
        }
        gOv004_AossScanBssid = gOv004_AossScanBssidBuffer;
    } else {
        MI_CpuFill8(gOv004_AossScanBssidBuffer, 0xff, 6);
        gOv004_AossScanBssid = gWcmAnyBssid;
    }
    if (name != 0 && nameLength > 0 && nameLength <= 0x20) {
        for (i = 0; i < nameLength; i++) {
            gOv004_AossScanNameBuffer[i] = *name++;
        }
        for (; i < 0x20; i++) {
            gOv004_AossScanNameBuffer[i] = 0;
        }
        gOv004_AossScanName = gOv004_AossScanNameBuffer;
    } else {
        MI_CpuFill8(gOv004_AossScanNameBuffer, 0xff, 0x20);
        gOv004_AossScanName = gWcmAnyNetworkName;
    }
    if (gOv004_AossDriverState == DRIVER_IDLE) {
        if (WCM_SearchAsync(gOv004_AossScanBssid, gOv004_AossScanName, gOv004_AossScanMode) ==
            WCM_RESULT_STARTED) {
            gOv004_AossDriverState = DRIVER_STARTING_SCAN;
            OS_RestoreIrq(irq);
            return 1;
        }
    } else if (Ov004_StartAossWcmTransition() == 1) {
        gOv004_AossDriverState = DRIVER_STARTING_SCAN;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
