#pragma thumb on
#include "ov004_aoss.h"
/* Reports a new step to the caller; -1 only clears the current one. */
extern int data_ov004_0220a03c;     /* the current step */
int func_ov004_021dcff8(int step) {
    if (step == -1) {
        data_ov004_0220a03c = step;
        return 0;
    }
    if (data_ov004_0220a03c != step) {
        data_ov004_0220a03c = step;
        return func_ov004_021de050(step);
    }
    return 0;
}
