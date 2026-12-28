#include "ov004_wifi.h"
#include <nitro/fs.h>

extern u32 Mb_GetGameBufferSize(CardFile *file);
extern int Mb_LoadGameImage(CardFile *file, void *image, u32 size);
extern int Mb_RegisterGame(const DownloadProgram *in, u8 *file);

int Ov004_RegisterMbGame(const DownloadProgram *in) {
    CardFile file;
    CardFile *p;
    int result = 0;

    if (in->filePath == 0) {
        p = 0;
    } else {
        FS_InitFile(&file);
        if (!FS_OpenFile(&file, in->filePath)) {
            return 0;
        }
        p = &file;
    }
    if (Mb_GetGameBufferSize(p)) {
        gOv004_MbWork->fileData = gOv004_MbWork->fileStorage;
        if (gOv004_MbWork->fileData != 0 &&
            Mb_LoadGameImage(p, gOv004_MbWork->fileData, 0x10000) &&
            Mb_RegisterGame(in, gOv004_MbWork->fileData)) {
            result = 1;
        }
    }
    if (p == &file) {
        FS_CloseFile(&file);
    }
    return result;
}
