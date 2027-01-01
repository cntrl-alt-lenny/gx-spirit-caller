#pragma thumb on
#include "game/ov004_wifi_scene.h"
#include "ov004_aoss.h"

/* Shuts the driver down and gives its memory back. Returns 0 on success or -1 on failure. */
int Ov004_EndAossDriver(void) {
    int running = 1;
    int result = -1;
    void *message;
    int irq;

    if (gOv004_AossFreeFunc == 0) {
        return result;
    }
    if (Ov004_EndAossWcm() == 0) {
        return -1;
    }
    do {
        OS_ReceiveMessage(&gOv004_AossMessageQueue, &message, 1);
        switch ((u32)message) {
        case DRIVER_MESSAGE_SCAN_ROUND:
        case DRIVER_MESSAGE_FOUND:
            break;
        case DRIVER_MESSAGE_CLOSED:
            running = 0;
            result = 0;
            gOv004_AossFreeFunc(gOv004_AossDriverMemory);
            break;
        /* These end it like any other; they are listed for the jump table. */
        case DRIVER_MESSAGE_STARTED:
        case DRIVER_MESSAGE_SCAN_STARTED:
        case DRIVER_MESSAGE_SCAN_ENDED:
        case DRIVER_MESSAGE_JOINED:
        case DRIVER_MESSAGE_LEFT:
        default:
            running = 0;
            break;
        }
    } while (running);
    irq = OS_DisableIrq();
    gOv004_AossMallocFunc = 0;
    gOv004_AossFreeFunc = 0;
    OS_RestoreIrq(irq);
    return result;
}
