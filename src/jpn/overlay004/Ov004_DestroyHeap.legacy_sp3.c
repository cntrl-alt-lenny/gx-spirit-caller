#include "../game/heap_ops.h"
#include "ov004_wifi.h"

void Ov004_DestroyHeap(void) {
    Heap_Finalise(gOv004_Heap);
    gOv004_Heap = 0;
}
