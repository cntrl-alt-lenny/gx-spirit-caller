#include "ov004_wifi.h"

#define HEAP_SIZE 0x40000

extern void *NNS_FndCreateExpHeapEx(void *address, u32 len, u16 flags);

void Ov004_CreateHeap(void *memory) {
    MI_CpuFill8(memory, 0, HEAP_SIZE);
    gOv004_Heap = NNS_FndCreateExpHeapEx(memory, HEAP_SIZE, 0);
    if (gOv004_Heap == 0) {
        OS_HaltForever();
    }
}
