#include "../game/touch_panel.h"

typedef struct {
    TpWork input;
    volatile unsigned short pendingRequests;
} TouchDriver;

extern TouchDriver gTpWork;

/* Success and recognised command errors clear the request bit. FIFO errors leave it pending. */
void TP_WaitBusy(int mask) {
    while (gTpWork.pendingRequests & mask) {
    }
}
