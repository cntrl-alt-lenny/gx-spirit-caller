/* nitro/fs.h: files.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_FS_H_
#define NITRO_FS_H_

#ifdef __cplusplus
extern "C" {
#endif

/* A file by its archive and its number in the archive's file table. */
typedef struct FsFileId {
    struct FSArchive *archive;
    unsigned int fileId;
} FsFileId;

/* 1 on success, 0 on failure. FS_ReadFile: the number of bytes, or -1. */
void FS_InitFile(void *file);
int FS_OpenFile(void *file, const char *path);
int FS_CloseFile(void *file);
/* origin: 0 start, 1 present position, 2 end. The position is kept inside the file. */
int FS_SeekFile(void *file, int offset, int origin);
int FS_ReadFile(void *file, void *dst, int size);

#ifdef __cplusplus
}
#endif

#endif
