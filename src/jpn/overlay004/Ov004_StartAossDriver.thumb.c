#pragma thumb on
#include "ov004_aoss.h"

#define DRIVER_MEMORY_SIZE 0x5890

/* Starts the driver in newly allocated memory. Returns 0, or -1 when that fails. */
int Ov004_StartAossDriver(void *(*alloc)(int size), void (*release)(void *p)) {
    int running = 1;
    void *message;
    int irq;

    OS_InitMessageQueue(&gOv004_AossMessageQueue, gOv004_AossMessages, 4);
    if (alloc == 0 || release == 0) {
        return -1;
    }
    irq = OS_DisableIrq();
    gOv004_AossMallocFunc = alloc;
    gOv004_AossFreeFunc = release;
    OS_RestoreIrq(irq);
    gOv004_AossDriverMemory = gOv004_AossMallocFunc(DRIVER_MEMORY_SIZE);
    if (gOv004_AossDriverMemory == 0) {
        return -1;
    }
    if (Ov004_StartAossWcm(Ov004_PostAossMessage, gOv004_AossDriverMemory,
                           DRIVER_MEMORY_SIZE) == 0) {
        running = 0;
    }
    while (running) {
        OS_ReceiveMessage(&gOv004_AossMessageQueue, &message, 1);
        switch ((u32)message) {
        case 4:
        case 5:
            break;
        case 6:
            return 0;
        /* These end it like any other; they are listed for the jump table. */
        case 1:
        case 2:
        case 15:
        default:
            running = 0;
            break;
        }
    }
    gOv004_AossFreeFunc(gOv004_AossDriverMemory);
    return -1;
}
