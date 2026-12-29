#include "../game/touch_driver.h"

/* Success and recognised command errors clear the request bit. FIFO errors leave it pending. */
void TP_WaitBusy(int mask) {
    while (gTpWork.pendingRequests & mask) {
    }
}
