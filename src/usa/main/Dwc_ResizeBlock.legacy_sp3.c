/* Resize with 32-byte alignment. */

#include "../game/dwc_status.h"

void *Dwc_ResizeBlock(int allocationKind, void *p, int oldSize, int newSize) {
    return Dwc_ResizeAlignedBlock(allocationKind, p, oldSize, newSize, 0x20);
}
