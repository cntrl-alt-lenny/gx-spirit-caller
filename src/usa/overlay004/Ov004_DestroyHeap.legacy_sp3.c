#include "ov004_wifi.h"

/* Finalises the settings heap. */
extern void Heap_Finalise(void *heap);

void Ov004_DestroyHeap(void) {
    Heap_Finalise(gOv004_Heap);
    gOv004_Heap = 0;
}
