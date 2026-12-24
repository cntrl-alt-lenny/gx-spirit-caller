#include "ov004_wifi.h"
#include <nitro/fs.h>

extern u32 func_020a2bf0(CardFile *file);
extern int func_020a2784(CardFile *file, void *header, u32 size);
extern int func_020a2418(const DownloadProgram *in, u8 *file);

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
    if (func_020a2bf0(p)) {
        gOv004_MbWork->fileData = gOv004_MbWork->fileStorage;
        if (gOv004_MbWork->fileData != 0 &&
            func_020a2784(p, gOv004_MbWork->fileData, 0x10000) &&
            func_020a2418(in, gOv004_MbWork->fileData)) {
            result = 1;
        }
    }
    if (p == &file) {
        FS_CloseFile(&file);
    }
    return result;
}
