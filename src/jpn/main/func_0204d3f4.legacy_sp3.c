/* Copy32 consumes source, destination and byte count in r0-r2. */
#include "../game/match_record.h"

extern void Copy32(const void *, void *, unsigned int);
typedef struct {
    char pad[0x340];
    unsigned int count;
    unsigned int value;
    unsigned int data[1];
} State;
void func_0204d3f4(unsigned int a, unsigned int *b) {
    int count = b[0] + 2;
    if ((unsigned int)count > 2) {
        int size = count - 2;
        void *destination = (char *)DwcMatch_GetWork() + 0x348;
        Copy32((char *)b + 4, destination, size << 2);
    }
    ((State *)DwcMatch_GetWork())->count = count - 1;
    ((State *)DwcMatch_GetWork())->value = a;
}
