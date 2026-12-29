#include "../game/dwc_memory.h"
#include "../game/dwc_status.h"

void *Dwc_AllocateMemory(int allocationKind, int size) {
    return gDwcAllocFunc(allocationKind, size, 32);
}
