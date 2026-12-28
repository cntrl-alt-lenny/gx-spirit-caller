#pragma thumb on
#include "ov004_aoss.h"

/* free, for the sockets. The name stays, as the baseline mentions it. */
void Ov004_AossSocketFree(int name, void *p, int unusedSize) {
    gOv004_AossFreeFunc(p);
}
