#include "../game/runtime_math.h"

int FX_GetSqrtResult(void) {
    while (*(volatile unsigned short *)0x040002b0 & 0x8000) {
        ;
    }
    return (*(volatile unsigned int *)0x040002b4 + 0x200) >> 10;
}
