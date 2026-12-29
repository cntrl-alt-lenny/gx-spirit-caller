#include "../game/dma.h"

void MIi_DMAFastCallback(void *unused) {
    void (*callback)(void *);
    void *arg;
    gMiGxCommandState.busy = 0;
    callback = gMiGxCommandState.callback;
    arg = gMiGxCommandState.arg;
    if (callback != 0) {
        callback(arg);
    }
}
