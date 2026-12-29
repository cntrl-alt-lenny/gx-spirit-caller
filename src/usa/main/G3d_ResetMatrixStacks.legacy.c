#include "../game/display_load.h"
#include "../game/model_resources.h"

typedef unsigned int u32;

void G3d_ResetMatrixStacks(void)
{
    int a;
    int b;
    *(u32 *)0x04000600 |= 0x8000;
    do {
    } while (G3X_GetMtxStackLevelPV(&a) != 0);
    do {
    } while (G3X_GetMtxStackLevelPJ(&b) != 0);
    *(u32 *)0x04000440 = 3;
    *(u32 *)0x04000454 = 0;
    *(u32 *)0x04000440 = 0;
    if (b != 0) {
        *(u32 *)0x04000448 = b;
    }
    *(u32 *)0x04000440 = 2;
    *(u32 *)0x04000448 = a;
    *(u32 *)0x04000454 = 0;
}
