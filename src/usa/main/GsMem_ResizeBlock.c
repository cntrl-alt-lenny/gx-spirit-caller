/* GsMem_ResizeBlock: 4-arg tail-call thunk into Dwc_ResizeBlock. */

extern void *Dwc_ResizeBlock(int allocationKind, void *p, int oldSize, int newSize);

void *GsMem_ResizeBlock(void *p, int size) {
    return Dwc_ResizeBlock(5, p, size, size);
}
