extern void *Dwc_AllocateMemory(int allocationKind, int size);

void *GsMem_Alloc(int size) {
    return Dwc_AllocateMemory(0x5, size);
}
