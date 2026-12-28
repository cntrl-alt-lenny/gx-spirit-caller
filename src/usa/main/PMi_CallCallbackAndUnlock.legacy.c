#include "../game/power.h"

/* The request has ended: lets the next one start, then calls the callback once. */
void PMi_CallCallbackAndUnlock(int result) {
    PowerCallback callback = gPmiWork.callback;
    int *out = gPmiWork.out;

    if (gPmiWork.busy != 0) {
        gPmiWork.busy = 0;
    }
    if (callback != 0) {
        gPmiWork.callback = 0;
        callback(result, out);
    }
}
