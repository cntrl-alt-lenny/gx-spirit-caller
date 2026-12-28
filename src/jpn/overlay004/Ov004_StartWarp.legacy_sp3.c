#include "ov004_wifi.h"

#define WARP_PRIORITY 15
#define WARP_NETWORKS 64
#define WARP_STACK_SIZE 0x800

extern int Ov004_StartWarpClient(int priority, int count, void (*report)(WarpStatus *status),
                                 void *(*alloc)(int size), void (*release)(void *block),
                                 int stackSize);

void Ov004_StartWarp(void) {
    gOv004_WarpStatus = Ov004_AllocCleared(sizeof(WarpStatus), -4);
    if (Ov004_StartWarpClient(WARP_PRIORITY, WARP_NETWORKS, Ov004_SetWarpStatus,
                              Ov004_AllocWarpMemory, Ov004_FreeWarpMemory, WARP_STACK_SIZE) != 1) {
        OS_HaltForever();
    }
    OS_Sleep(10);
}
