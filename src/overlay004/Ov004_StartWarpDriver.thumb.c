#pragma thumb on
#include "ov004_warp.h"

/* Rounds an address up to a multiple of 32; the sum is a 64-bit one. */
#define ALIGN32(p) ((u32)(((u64)(u32)(p) + 31) & ~31))

/* What Ov004_StartWarpWcm gets: a fixed part, and more for each network. */
#define WCM_MEMORY_SIZE(count) ((count) * 0xd0 + 0x2490)

/* Starts the driver, with room for `count` networks. Returns WARP_OK, or the error. */
int Ov004_StartWarpDriver(int count) {
    int running = 1;
    int message;
    int result;

    gOv004_WarpScanLimit = count;
    Ov004_ClearWarpMessages();
    /* 2 * 32: room to round both parts up */
    gOv004_WarpDriverMemory = gOv004_WarpMallocFunc(
        WCM_MEMORY_SIZE(count) + 2 * 32 + count * sizeof(ClientNetwork));
    if (gOv004_WarpDriverMemory == 0) {
        return WARP_NO_MEMORY;
    }
    gOv004_WarpDriverPart = (u8 *)ALIGN32(gOv004_WarpDriverMemory);
    gOv004_WarpScans = (ClientNetwork *)ALIGN32(gOv004_WarpDriverPart + WCM_MEMORY_SIZE(count));
    if (Ov004_StartWarpWcm(Ov004_PostWarpMessage, gOv004_WarpDriverPart,
                           WCM_MEMORY_SIZE(count)) == 0) {
        return WARP_NO_NETWORK;
    }
    do {
        OS_Sleep(10);
        while ((message = Ov004_TakeWarpMessage()) != 0) {
            switch (message) {
            case DRIVER_MESSAGE_SCAN_ROUND:
            case DRIVER_MESSAGE_FOUND:
                break;
            case DRIVER_MESSAGE_STARTED:
                running = 0;
                result = WARP_OK;
                break;
            default:
                running = 0;
                result = WARP_NO_NETWORK;
                break;
            }
        }
    } while (running);
    return result;
}
