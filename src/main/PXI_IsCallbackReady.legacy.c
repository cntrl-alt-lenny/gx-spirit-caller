#include <nitro/pxi.h>

typedef struct {
    char pad0[0x388];
    unsigned int ready[2];
} SharedWork;

/* Each processor sets a tag bit on callback registration and clears it on removal. */
int PXI_IsCallbackReady(int tag, int processor) {
    SharedWork *work = (SharedWork *)0x027ffc00;

    return (work->ready[processor] & (1 << tag)) ? 1 : 0;
}
