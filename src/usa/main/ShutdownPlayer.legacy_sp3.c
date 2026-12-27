#include <nnsys/fnd.h>

extern char data_021a4788[];
extern char data_021a477c[];

void ShutdownPlayer(char *player) {
    void *f0 = *(void **)player;

    if (f0 != 0) {
        *(int *)f0 = 0;
        *(void **)player = 0;
    }

    void *f4 = *(void **)(player + 0x4);
    NNS_FndRemoveListObject(f4, player);
    *(void **)(player + 0x4) = 0;

    void *f8 = *(void **)(player + 0x8);
    if (f8 != 0) {
        NNS_FndAppendListObject((char *)f4 + 0xc, f8);
        f8 = *(void **)(player + 0x8);
        *(int *)((char *)f8 + 0xc) = 0;
        *(void **)(player + 0x8) = 0;
    }

    NNS_FndRemoveListObject(data_021a4788, player);
    NNS_FndAppendListObject(data_021a477c, player);
    *(unsigned char *)(player + 0x2c) = 0;
}
