#pragma thumb on
#include "ov004_aoss.h"

/* Ends the wireless driver and waits for its answer: 0 for message 14, -1 for
 * any other. */
int Ov004_LeaveAossNetwork(void) {
    int running;
    int result = -1;
    void *message;

    if (Ov004_LeaveAossWcm() != 0) {
        running = 1;
        do {
            OS_ReceiveMessage(&gOv004_AossMessageQueue, &message, 1);
            switch ((u32)message) {
            case 14:
                result = 0;
                running = 0;
                break;
            default:
                running = 0;
                break;
            }
        } while (running);
    }
    return result;
}
