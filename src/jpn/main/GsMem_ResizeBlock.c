/* GsMem_ResizeBlock: 4-arg tail-call thunk into Dwc_ResizeBlock. */

extern void *Dwc_ResizeBlock(int heap, void *p, int size, int d);

void *GsMem_ResizeBlock(void *p, int size) {
    return Dwc_ResizeBlock(5, p, size, size);
}
