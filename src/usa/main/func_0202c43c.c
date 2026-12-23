/* func_0202c43c: remembers the object at 0x8 of data_0219a85c and clears it (4 bytes). */
#include <nitro/mi.h>

extern char data_0219a85c[];

void func_0202c43c(void *a0) {
    *(void **)(data_0219a85c + 8) = a0;
    Fill32(0, a0, 4);
}
