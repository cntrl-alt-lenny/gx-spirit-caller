/* func_0202c24c: remembers the object at 0x4 of data_0219a93c and clears it (12 bytes). */
#include <nitro/mi.h>

extern char data_0219a93c[];

void func_0202c24c(void *a0) {
    *(void **)(data_0219a93c + 4) = a0;
    Fill32(0, a0, 12);
}
