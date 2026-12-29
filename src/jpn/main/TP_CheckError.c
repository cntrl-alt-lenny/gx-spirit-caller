#include "../game/touch_driver.h"

/* Nonzero if a request of one of the kinds in `mask` failed. */
unsigned int TP_CheckError(unsigned int mask) {
    return gTpWork.errors & mask;
}
