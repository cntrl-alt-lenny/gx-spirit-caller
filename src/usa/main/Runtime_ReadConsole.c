#include "../game/standard_file.h"

int Runtime_ReadConsole(void *self, char *arr, unsigned int *countPtr) {
    unsigned int i;
    unsigned int count = *countPtr;
    for (i = 0; i < count; i++) {
        int c = sys_readc();
        arr[i] = c;
        if ((unsigned char)c == 0xd || (unsigned char)c == 0xa) {
            *countPtr = i + 1;
            break;
        }
    }
    return 0;
}
