/* Resize with 32-byte alignment. */

extern void *Dwc_ResizeAlignedBlock(int allocationKind, void *p, int oldSize, int newSize,
        int align);

void *Dwc_ResizeBlock(int allocationKind, void *p, int oldSize, int newSize) {
    return Dwc_ResizeAlignedBlock(allocationKind, p, oldSize, newSize, 0x20);
}
