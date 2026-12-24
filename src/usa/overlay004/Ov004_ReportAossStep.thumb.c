#pragma thumb on
#include "ov004_aoss.h"

extern int gOv004_AossStep;     /* the current step */

/* Reports a new step to the caller; -1 only clears the current one. */
int Ov004_ReportAossStep(int step) {
    if (step == -1) {
        gOv004_AossStep = step;
        return 0;
    }
    if (gOv004_AossStep != step) {
        gOv004_AossStep = step;
        return Ov004_CallAossStepFunc(step);
    }
    return 0;
}
