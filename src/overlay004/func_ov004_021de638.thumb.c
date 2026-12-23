#pragma thumb on
#include "ov004_aoss.h"
/* Shuts the driver down and gives its memory back: 0 for message 20, -1 for any
 * other. */
int func_ov004_021de638(void) {
    int running = 1;
    int result = -1;
    u32 message;
    int irq;
    if (data_ov004_022923dc == 0) return result;
    if (func_ov004_021dea98() == 0) return -1;
    do {
        OS_ReceiveMessage(&data_ov004_022923f0, &message, 1);
        switch (message) {
        case 4:
        case 5:
            break;
        case 20:
            running = 0;
            result = 0;
            data_ov004_022923dc(data_ov004_022923d8);
            break;
        /* These end it like any other; they are listed for the jump table. */
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
        default:
            running = 0;
            break;
        }
    } while (running);
    irq = OS_DisableIrq();
    data_ov004_022923d0 = 0;
    data_ov004_022923dc = 0;
    OS_RestoreIrq(irq);
    return result;
}
