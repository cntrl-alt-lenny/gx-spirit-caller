#include "ov004_wifi.h"

/* Of variables with the same size, the compiler places the first one last. */
u32 gOv004_OldIrqMask;
IrqHandler gOv004_OldVBlankHandler;
