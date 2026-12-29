#include "../game/touch_driver.h"

/* Leave the output untouched if the single sample request failed. */
int TP_WaitRawResult(TouchSample *out) {
    TP_WaitBusy(1);
    if (gTpWork.errors & 1) {
        return 1;
    }
    *out = gTpWork.sample;
    return 0;
}
