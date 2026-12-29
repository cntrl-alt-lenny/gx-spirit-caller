#include "../game/download_images.h"
#include "../game/download_play.h"
#include "ov004_wifi.h"
#include "../game/fs_file.h"

typedef struct FsFile MbFile;
struct MbImage;

int Ov004_RegisterMbGame(const MbProgram *in) {
    FsFile file;
    FsFile *p;
    int result = 0;

    if (in->path == 0) {
        p = 0;
    } else {
        FS_InitFile(&file);
        if (!FS_OpenFile(&file, in->path)) {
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
