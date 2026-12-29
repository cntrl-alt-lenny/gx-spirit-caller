/* The three arguments occupy r0 to r2, leaving r3 for the indirect call. */
#include "../game/dwc_status.h"

extern void (*gDwcFreeFunc)(int, void *, int);

void Dwc_FreeMemory(int allocationKind, void *memory, int size) {
    gDwcFreeFunc(allocationKind, memory, size);
}
