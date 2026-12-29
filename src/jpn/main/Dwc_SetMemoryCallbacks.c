extern int gDwcAllocFunc;
extern int gDwcFreeFunc;

void Dwc_SetMemoryCallbacks(int a, int b) {
    gDwcAllocFunc = a;
    gDwcFreeFunc = b;
}
