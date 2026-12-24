#pragma thumb on
#include "ov004_aoss.h"

/* Calls the caller's step function, if there is one. */
int Ov004_CallAossStepFunc(int step) {
    if (gOv004_AossStepFunc != 0) {
        gOv004_AossStepFunc(step);
    }
    return 0;
}
