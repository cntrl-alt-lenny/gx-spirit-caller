#pragma thumb on
#include "ov004_aoss.h"

/* Disconnects from the network and waits for the result. Returns 0 for message 14 or -1 on
 * failure. */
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
