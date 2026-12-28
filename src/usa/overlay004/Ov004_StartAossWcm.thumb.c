#pragma thumb on
#include "ov004_aoss.h"

#define WCM_WORK_SIZE 0x2300

/* Starts the wireless driver. The memory holds the key, the configuration, the
 * manager's work, the network to join and the receive buffer. */
int Ov004_StartAossWcm(void (*handler)(int message, int value), void *memory, int size) {
    int irq = OS_DisableIrq();

    gOv004_AossJoinKey = memory;
    gOv004_AossWcmConfig = (WcmConfig *)ALIGN_AFTER(memory, 0x50, 4);
    gOv004_AossWcmWork = (u8 *)ALIGN_AFTER(gOv004_AossWcmConfig, sizeof(WcmConfig), 32);
    gOv004_AossJoinDesc = (ClientNetwork *)ALIGN_AFTER(gOv004_AossWcmWork, WCM_WORK_SIZE, 32);
    gOv004_AossWcmConfig->apListBuffer =
        (void *)ALIGN_AFTER(gOv004_AossJoinDesc, sizeof(ClientNetwork), 32);
    gOv004_AossWcmConfig->apListSize = (u32)memory + size - (u32)gOv004_AossWcmConfig->apListBuffer;
    gOv004_AossWcmConfig->apListMode = 0;
    gOv004_AossWcmConfig->dmaNo = 3;
    gOv004_AossWcmHandler = handler;
    if (gOv004_AossDriverState == 0) {
        if (WCM_Init(gOv004_AossWcmWork, WCM_WORK_SIZE) != 0) {
            OS_RestoreIrq(irq);
            return 0;
        }
        gOv004_AossDriverState = 1;
    }
    if (gOv004_AossDriverState == 1) {
        if (WCM_StartupAsync(gOv004_AossWcmConfig, Ov004_HandleAossWcmAnswer) != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        gOv004_AossDriverState = 4;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
