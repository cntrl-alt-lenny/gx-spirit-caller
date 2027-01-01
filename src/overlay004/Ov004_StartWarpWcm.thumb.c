#pragma thumb on
#include "ov004_warp.h"

/* Starts the wireless driver. The memory holds the key, the configuration, the
 * manager's work, the network to join and the receive buffer. */
int Ov004_StartWarpWcm(void (*handler)(int message, int value), void *memory, int size) {
    int irq = OS_DisableIrq();

    gOv004_WarpJoinKey = memory;
    gOv004_WarpWcmConfig = (WcmConfig *)ALIGN_AFTER(memory, 0x60, 4);
    gOv004_WarpWcmWork = (u8 *)ALIGN_AFTER(gOv004_WarpWcmConfig, sizeof(WcmConfig), 32);
    gOv004_WarpJoinDesc = (ClientNetwork *)ALIGN_AFTER(gOv004_WarpWcmWork, WCM_WORK_MIN_SIZE, 32);
    gOv004_WarpWcmConfig->apListBuffer =
        (void *)ALIGN_AFTER(gOv004_WarpJoinDesc, sizeof(ClientNetwork), 32);
    gOv004_WarpWcmConfig->apListSize = (u32)memory + size - (u32)gOv004_WarpWcmConfig->apListBuffer;
    gOv004_WarpWcmConfig->apListMode = 0;
    gOv004_WarpWcmConfig->dmaNo = 3;
    gOv004_WarpWcmHandler = handler;
    if (gOv004_WarpDriverState == DRIVER_OFF) {
        if (WCM_Init(gOv004_WarpWcmWork, WCM_WORK_MIN_SIZE) != WCM_RESULT_OK) {
            OS_RestoreIrq(irq);
            return 0;
        }
        gOv004_WarpDriverState = DRIVER_READY;
    }
    if (gOv004_WarpDriverState == DRIVER_READY) {
        if (WCM_StartupAsync(gOv004_WarpWcmConfig, Ov004_HandleWarpWcmAnswer) !=
            WCM_RESULT_STARTED) {
            OS_RestoreIrq(irq);
            return 0;
        }
        gOv004_WarpDriverState = DRIVER_BECOMING_IDLE;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
