#include "../game/dwc_memory.h"

/* Of variables with the same size, the compiler places the first one last. */
DwcAllocate gDwcAllocFunc;
DwcRelease gDwcFreeFunc;
