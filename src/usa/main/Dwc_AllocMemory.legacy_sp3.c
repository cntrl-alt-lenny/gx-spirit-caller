#include "../game/dwc_memory.h"
#include "../game/dwc_status.h"

void *Dwc_AllocMemory(int allocationKind, int size, int alignment) {
    return gDwcAllocFunc(allocationKind, size, alignment);
}
