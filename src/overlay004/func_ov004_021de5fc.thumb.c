#pragma thumb on
#include "ov004_aoss.h"
/* Ends the wireless driver and waits for its answer: 0 for message 14, -1 for
 * any other. */
int func_ov004_021de5fc(void) {
    int running;
    int result = -1;
    u32 message;
    if (func_ov004_021deb01_unk() != 0) {
        running = 1;
        do {
            func_020924c0(&data_ov004_022923f0, &message, 1);
            switch (message) {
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
