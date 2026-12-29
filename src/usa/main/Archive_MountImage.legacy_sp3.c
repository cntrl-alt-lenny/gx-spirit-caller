#include "../game/buddy_service.h"
#include "../game/file_system.h"

/* Runtime_GetStringLength  the length */

/* The blocks of an archive file (NARC): names, file table and file data. */
#define NARC_NAMES_BLOCK 0x464e5442 /* 'FNTB' */
#define NARC_TABLE_BLOCK 0x46415442 /* 'FATB' */
#define NARC_DATA_BLOCK 0x46494d47  /* 'FIMG' */

extern int IsValidArchiveBinary(NarcHeader *header);

/* Mounts an archive file that is in memory under `name`. Returns 0 on failure. */
int Archive_MountImage(MountedArchive *self, const char *name, NarcHeader *file) {
    NarcBlock *fat = 0;
    NarcBlock *fnt = 0;
    NarcBlock *img = 0;
    unsigned int image;
    int i;
    NarcBlock *block;

    if (IsValidArchiveBinary(file) == 0) {
        return 0;
    }
    block = (NarcBlock *)((char *)file + file->headerSize);
    for (i = 0; i < file->blockCount; i++) {
        switch (block->magic) {
        case NARC_NAMES_BLOCK:
            fnt = block;
            break;
        case NARC_TABLE_BLOCK:
            fat = block;
            break;
        case NARC_DATA_BLOCK:
            img = block;
            break;
        }
        block = (NarcBlock *)((char *)block + block->size);
    }
    FS_InitArchive(&self->archive);
    self->file = file;
    self->fat = fat;
    image = (unsigned int)img + sizeof(NarcBlock);
    self->image = (char *)image;
    if (FS_RegisterArchiveName(&self->archive, name, Runtime_GetStringLength(name)) == 0) {
        return 0;
    }
    /* The file table has a count before its entries. */
    if (FS_LoadArchive(&self->archive, image, (unsigned int)fat + 12 - image, fat->size - 12,
            (unsigned int)fnt + sizeof(NarcBlock) - image, fnt->size - sizeof(NarcBlock), 0, 0) != 0) {
        return 1;
    }
    FS_ReleaseArchiveName(&self->archive);
    return 0;
}
