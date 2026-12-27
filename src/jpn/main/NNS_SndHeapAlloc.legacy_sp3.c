#include <nnsys/fnd.h>

extern void *NNS_FndAllocFromFrmHeapEx(void *heap, int requested, int align);
extern void *NNS_FndGetPrevListObject(void *list, void *object);

void *NNS_SndHeapAlloc(void *self, int size, int param3, int param4, int param5) {
    int alignedSize = ((size + 0x1f) & ~0x1f) + 0x20;
    void *block = NNS_FndAllocFromFrmHeapEx(*(void **)self, alignedSize, 0x20);
    void *ret;
    if (block == 0) {
        return 0;
    }
    ret = NNS_FndGetPrevListObject((char *)self + 4, 0);
    *(int *)((char *)block + 8) = size;
    *(int *)((char *)block + 0xc) = param3;
    *(int *)((char *)block + 0x10) = param4;
    *(int *)((char *)block + 0x14) = param5;
    NNS_FndAppendListObject(ret, block);
    return (char *)block + 0x20;
}
