#include "ov004_wifi.h"

#define HEAP_SIZE 0x40000

extern void *NNS_FndCreateExpHeapEx(u32 start, u32 size, int flags);

void Ov004_CreateHeap(void *memory) {
    MI_CpuFill8(memory, 0, HEAP_SIZE);
    gOv004_Heap = NNS_FndCreateExpHeapEx((u32)memory, HEAP_SIZE, 0);
    if (gOv004_Heap == 0) {
        func_02093b08();
    }
}
