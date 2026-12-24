#pragma thumb on
#include "ov004_aoss.h"

/* Waits. */
void Ov004_AossSleep(u32 milliseconds) {
    OS_Sleep(milliseconds);
}
