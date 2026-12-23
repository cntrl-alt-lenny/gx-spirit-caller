#pragma thumb on
#include "ov004_aoss.h"

#define DRIVER_MEMORY_SIZE 0x5890

/* Starts the driver in newly allocated memory. Returns 0, or -1 when that fails. */
int func_ov004_021de4e0(void *(*alloc)(int size), void (*release)(void *p)) {
    int running = 1;
    u32 message;
    int irq;
    OS_InitMessageQueue(&data_ov004_02292190, data_ov004_02292180, 4);
    if (alloc == 0 || release == 0) return -1;
    irq = OS_DisableIrq();
    data_ov004_02292170 = alloc;
    data_ov004_0229217c = release;
    OS_RestoreIrq(irq);
    data_ov004_02292178 = data_ov004_02292170(DRIVER_MEMORY_SIZE);
    if (data_ov004_02292178 == 0) return -1;
    if (func_ov004_021de6dc(func_ov004_021de5e4, data_ov004_02292178, DRIVER_MEMORY_SIZE) == 0) {
        running = 0;
    }
    while (running) {
        OS_ReceiveMessage(&data_ov004_02292190, &message, 1);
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
    data_ov004_0229217c(data_ov004_02292178);
    return -1;
}
