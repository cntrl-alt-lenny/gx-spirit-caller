#pragma thumb on
#include "ov004_aoss.h"

#define DRIVER_MEMORY_SIZE 0x5890

/* Starts the driver in newly allocated memory. Returns 0, or -1 when that fails. */
int func_ov004_021de6f4(void *(*alloc)(int size), void (*release)(void *p)) {
    int running = 1;
    u32 message;
    int irq;
    OS_InitMessageQueue(&data_ov004_022923f0, data_ov004_022923e0, 4);
    if (alloc == 0 || release == 0) return -1;
    irq = OS_DisableIrq();
    data_ov004_022923d0 = alloc;
    data_ov004_022923dc = release;
    OS_RestoreIrq(irq);
    data_ov004_022923d8 = data_ov004_022923d0(DRIVER_MEMORY_SIZE);
    if (data_ov004_022923d8 == 0) return -1;
    if (func_ov004_021de8f0(func_ov004_021de7f8, data_ov004_022923d8, DRIVER_MEMORY_SIZE) == 0) {
        running = 0;
    }
    while (running) {
        OS_ReceiveMessage(&data_ov004_022923f0, &message, 1);
        switch (message) {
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
    data_ov004_022923dc(data_ov004_022923d8);
    return -1;
}
