#include <nnsys/fnd.h>

extern char data_021a4788[];
extern char data_021a477c[];

void ShutdownPlayer(char *a0) {
    void *f0 = *(void **)a0;

    if (f0 != 0) {
        *(int *)f0 = 0;
        *(void **)a0 = 0;
    }

    void *f4 = *(void **)(a0 + 0x4);
    NNS_FndRemoveListObject(f4, a0);
    *(void **)(a0 + 0x4) = 0;

    void *f8 = *(void **)(a0 + 0x8);
    if (f8 != 0) {
        NNS_FndAppendListObject((char *)f4 + 0xc, f8);
        f8 = *(void **)(a0 + 0x8);
        *(int *)((char *)f8 + 0xc) = 0;
        *(void **)(a0 + 0x8) = 0;
    }

    NNS_FndRemoveListObject(data_021a4788, a0);
    NNS_FndAppendListObject(data_021a477c, a0);
    *(unsigned char *)(a0 + 0x2c) = 0;
}
