#include "../game/dwc_memory.h"

void Dwc_SetMemoryCallbacks(DwcAllocate allocate, DwcRelease release) {
    gDwcAllocFunc = allocate;
    gDwcFreeFunc = release;
}
