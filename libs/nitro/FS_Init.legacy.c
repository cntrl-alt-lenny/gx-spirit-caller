#include <nitro/types.h>

extern s32 gFsInitialised; /* set once the file system runs */
extern void Fs_InitRomArchive(u32 dmaChannel);

/* Starts the file system, the first time only. */
void FS_Init(u32 dmaChannel) {
    if (gFsInitialised != 0) {
        return;
    }
    gFsInitialised = 1;
    Fs_InitRomArchive(dmaChannel);
}
