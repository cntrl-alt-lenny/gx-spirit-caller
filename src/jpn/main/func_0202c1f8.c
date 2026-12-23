/* func_0202c1f8: remembers the object at 0x4 of data_0219a85c and clears it (12 bytes). */
#include <nitro/mi.h>

extern char data_0219a85c[];

void func_0202c1f8(void *a0) {
    *(void **)(data_0219a85c + 4) = a0;
    Fill32(0, a0, 12);
}
