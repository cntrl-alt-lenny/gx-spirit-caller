#include <nitro/types.h>

extern s32 data_021a8318; /* set once the file system runs */
extern void func_02098478(u32 dmaChannel);

/* Starts the file system, the first time only. */
void FS_Init(u32 dmaChannel) {
    if (data_021a8318 != 0) {
        return;
    }
    data_021a8318 = 1;
    func_02098478(dmaChannel);
}
