#include "ov004_wifi.h"

/* Finalises the settings heap. */
extern void func_0207d4d0(void *heap);

void Ov004_DestroyHeap(void) {
    func_0207d4d0(gOv004_Heap);
    gOv004_Heap = 0;
}
