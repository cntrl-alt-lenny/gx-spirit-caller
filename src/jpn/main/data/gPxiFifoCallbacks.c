#include "../../game/os_state.h"
#include "../../game/pxi_callbacks.h"

unsigned short gPxiFifoInitialised;
void (*gPxiFifoCallbacks[32])(int, unsigned int, int);
