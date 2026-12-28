extern void *Dwc_AllocateMemory(int n, int a);

void *GsMem_Alloc(int size) {
    return Dwc_AllocateMemory(0x5, size);
}
