extern void Dwc_FreeMemory(int allocationKind, void *memory, int size);

void GsMem_Free(void *block) {
    Dwc_FreeMemory(5, block, 0);
}
