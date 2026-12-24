#include <nitro/mi.h>

extern void *DwcMatch_GetWork(void);
/* Copy32 consumes source, destination and byte count in r0-r2. */
typedef struct {
    char pad[0x348];
    unsigned int count;
    unsigned int value;
    unsigned int data[1];
} State;
void func_0204d468(unsigned int a, unsigned int *b) {
    int count = b[0] + 2;
    if ((unsigned int)count > 2) {
        int size = count - 2;
        void *destination = (char *)DwcMatch_GetWork() + 0x350;
        Copy32((char *)b + 4, destination, size << 2);
    }
    ((State *)DwcMatch_GetWork())->count = count - 1;
    ((State *)DwcMatch_GetWork())->value = a;
}






