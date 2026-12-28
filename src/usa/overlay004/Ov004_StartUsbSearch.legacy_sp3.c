#include "ov004_wifi.h"
#include <nitro/os_time.h>
#include <nitro/wm_state.h>

extern const u8 gOv004_UsbConnectorName[];
extern const ScanRequest gOv004_UsbScanParams;

extern void OS_GetOwnerInfo(struct OwnerInfo *out);

/* Start the wireless search. Allocates the work area, starts the wireless library, waits until it
 * is idle, fills in the scan settings (with the owner's nickname in the network name) and begins
 * scanning. Returns 1 when the scan has started; frees the work area and returns 0 otherwise. */
int Ov004_StartUsbSearch(UsbApCallback callback) {
    ConsoleOwner owner;

    gOv004_UsbSearch = Ov004_AllocCleared(sizeof(UsbApSearch), 0x20);
    gOv004_UsbSearch->callback = callback;
    gOv004_UsbSearch->scanStart = OS_GetTick();

    if (WM_Initialize(gOv004_UsbSearch, (WmCallback)Ov004_HandleUsbScan, 3) == 2) {
        do {
            WM_ReadStatus(&gOv004_UsbSearch->status);
        } while (gOv004_UsbSearch->status.state != 2);

        gOv004_UsbSearch->scan = gOv004_UsbScanParams;
        gOv004_UsbSearch->scan.scanMemory = gOv004_UsbSearch->scanMemory;
        gOv004_UsbSearch->scan.scanPeriod = WM_GetDispersionScanPeriod();
        OS_GetOwnerInfo(&owner);
        func_02094688(gOv004_UsbConnectorName, gOv004_UsbSearch->scan.name.id, 8);
        gOv004_UsbSearch->scan.name.searching = 1;
        func_02094688(owner.displayName, gOv004_UsbSearch->scan.name.displayName,
                      owner.nameChars * 2);

        if (Ov004_ScanUsbConnectors()) {
            gOv004_UsbSearch->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_ReportUsbConnectors, 0,
                                                   UI_TASK_PRIORITY);
            return 1;
        }
    }

    Ov004_FreeAndClear(&gOv004_UsbSearch);
    return 0;
}
