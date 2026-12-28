#include "../game/file_system.h"

/* The blocks of an archive file (NARC): names, file table and file data. */
#define NARC_NAMES_BLOCK 0x464e5442 /* 'FNTB' */
#define NARC_TABLE_BLOCK 0x46415442 /* 'FATB' */
#define NARC_DATA_BLOCK 0x46494d47  /* 'FIMG' */

typedef struct NarcBlock {
    unsigned int magic;
    int size; /* with these two words */
} Block;

extern int IsValidArchiveBinary(NarcHeader *header);
extern void FS_InitArchive(FSArchive *archive);
extern int Runtime_GetStringLength(const char *text); /* the length */
extern int FS_RegisterArchiveName(FSArchive *archive, const char *name, int length);
extern void FS_ReleaseArchiveName(FSArchive *archive);

/* Mounts an archive file that is in memory under `name`. Returns 0 on failure. */
int Archive_MountImage(MountedArchive *self, const char *name, NarcHeader *file) {
    Block *fat = 0;
    Block *fnt = 0;
    Block *img = 0;
    unsigned int image;
    int i;
    Block *block;

    if (IsValidArchiveBinary(file) == 0) {
        return 0;
    }
    block = (Block *)((char *)file + file->headerSize);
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
        block = (Block *)((char *)block + block->size);
    }
    FS_InitArchive(&self->archive);
    self->file = file;
    self->fat = fat;
    image = (unsigned int)img + sizeof(Block);
    self->image = (char *)image;
    if (FS_RegisterArchiveName(&self->archive, name, Runtime_GetStringLength(name)) == 0) {
        return 0;
    }
    /* The file table has a count before its entries. */
    if (FS_LoadArchive(&self->archive, image, (unsigned int)fat + 12 - image, fat->size - 12,
            (unsigned int)fnt + sizeof(Block) - image, fnt->size - sizeof(Block), 0, 0) != 0) {
        return 1;
    }
    FS_ReleaseArchiveName(&self->archive);
    return 0;
}
