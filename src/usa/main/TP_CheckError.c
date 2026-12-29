#include "../game/touch_panel.h"

extern TpWork gTpWork;

/* Nonzero if a request of one of the kinds in `mask` failed. */
unsigned int TP_CheckError(unsigned int mask) {
    return gTpWork.errors & mask;
}
