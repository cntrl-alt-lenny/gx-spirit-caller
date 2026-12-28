typedef void *(*fn_t)(int x, int y, int z);
extern fn_t gDwcAllocFunc;

void *Dwc_AllocateMemory(int arg0, int arg1) {
    return gDwcAllocFunc(arg0, arg1, 0x20);
}
