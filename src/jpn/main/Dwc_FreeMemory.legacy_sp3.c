/* The three arguments occupy r0 to r2, leaving r3 for the indirect call. */
#include "../game/dwc_memory.h"
#include "../game/dwc_status.h"

void Dwc_FreeMemory(int allocationKind, void *memory, int size) {
    gDwcFreeFunc(allocationKind, memory, size);
}
