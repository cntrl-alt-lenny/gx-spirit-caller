#include "../game/dwc_status.h"

extern void *(*gDwcAllocFunc)(int, int, int);

void *Dwc_AllocMemory(int allocationKind, int size, int alignment) {
    return gDwcAllocFunc(allocationKind, size, alignment);
}
