extern void Dwc_FreeMemory(int a, void *b, int c);

void GsMem_Free(void *block) {
    Dwc_FreeMemory(5, block, 0);
}
