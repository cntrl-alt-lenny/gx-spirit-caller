/* FX_GetDivResultFx64c: wait for the divider and read its 64-bit result. */
#include "../game/runtime_math.h"

#define REG_DIVCNT (*(volatile unsigned short *)0x04000280)
#define REG_DIV_RESULT (*(volatile long long *)0x040002a0)
#define DIV_BUSY 0x8000

long long FX_GetDivResultFx64c(void) {
    while (REG_DIVCNT & DIV_BUSY) {
    }
    return REG_DIV_RESULT;
}
