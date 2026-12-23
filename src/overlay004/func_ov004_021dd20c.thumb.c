#pragma thumb on
#include "ov004_aoss.h"
/* Reports a new step to the caller; -1 only clears the current one. */
extern int data_ov004_0220a29c;     /* the current step */
int func_ov004_021dd20c(int step) {
    if (step == -1) {
        data_ov004_0220a29c = step;
        return 0;
    }
    if (data_ov004_0220a29c != step) {
        data_ov004_0220a29c = step;
        return func_ov004_021de264(step);
    }
    return 0;
}
