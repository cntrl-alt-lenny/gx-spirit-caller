#include "../game/dwc_status.h"

extern void *(*gDwcAllocFunc)(int allocationKind, int size, int alignment);

void *Dwc_AllocateMemory(int allocationKind, int size) {
    return gDwcAllocFunc(allocationKind, size, 32);
}
