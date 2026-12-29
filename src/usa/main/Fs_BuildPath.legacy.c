#include <nitro/types.h>
#include <nitro/fs_inner.h>
#include "../game/file_system.h"

#define NO_PATH_ID 0x10000

typedef struct {
    char *buffer;
    u32 capacity;
    u16 size, dirId;
} PathOutput;

extern void FSi_SeekDirDirect(void *file, s32 dirId);
extern void MI_CpuCopyBytes(const void *source, void *destination, u32 size);
extern char gFsDriveSeparator[];

static inline int isDirectory(FsFile *file) {
    if (file->flags & FS_FILE_IS_DIR) {
        return 1;
    } else {
        return 0;
    }
}

/* Cache the directory and length for the second pass, which fills the path backwards. */
int Fs_BuildPath(void *file) {
    FsFile *input = file;
    FsDirEntry entry;
    FsFile ctx;
    FSArchive *archive;
    PathOutput *out;
    u32 dirId;
    u32 fileId;
    char *buffer;
    u32 size;
    u32 parent, length, pos, len;

    archive = input->archive;
    out = (PathOutput *)&input->arg;
    FS_InitFile(&ctx);
    ctx.archive = input->archive;
    if (isDirectory(input) != 0U) {
        fileId = NO_PATH_ID;
        dirId = input->open.directory.next.dirId;
    } else {
        fileId = input->open.file.id;
        if (out->size) {
            dirId = out->dirId;
        } else {
            u32 i = 0, count = 0;

            dirId = NO_PATH_ID;
            do {
                FSi_SeekDirDirect(&ctx, i);
                if (i == 0) {
                    count = ctx.open.directory.parent;
                }
                ctx.arg.readDir.entry = &entry;
                ctx.arg.readDir.skipName = 1;
                if (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK) {
                    do {
                        if (entry.isDirectory == 0 && entry.id.file.fileId == fileId) {
                            dirId = ctx.open.directory.next.dirId;
                            break;
                        }
                    } while (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK);
                }
                if (dirId != NO_PATH_ID) {
                    break;
                }
                i++;
            } while (i < count);
        }
    }
    if (dirId == NO_PATH_ID) {
        out->size = 0;
        return FS_RESULT_FAILED;
    }
    if (out->size == 0) {
        length = 0;
        if (archive->name <= 0xff) {
            length += 1;
        } else if (archive->name <= 0xff00) {
            length += 2;
        } else {
            length += 3;
        }
        length += 2;
        if (fileId != NO_PATH_ID) {
            length += entry.nameLength;
        }
        parent = dirId;
        if (dirId != 0) {
            FSi_SeekDirDirect(&ctx, dirId);
            do {
                FSi_SeekDirDirect(&ctx, ctx.open.directory.parent);
                ctx.arg.readDir.entry = &entry;
                ctx.arg.readDir.skipName = 1;
                if (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK) {
                    do {
                        if (entry.isDirectory != 0 && entry.id.dir.dirId == parent) {
                            length += entry.nameLength + 1;
                            break;
                        }
                    } while (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK);
                }
                parent = ctx.open.directory.next.dirId;
            } while (parent != 0);
        }
        out->size = length + 1;
        out->dirId = dirId;
    }
    buffer = out->buffer;
    if (buffer == 0) {
        return FS_RESULT_OK;
    }
    size = out->size;
    if (out->capacity < size) {
        return FS_RESULT_FAILED;
    }
    pos = 0;
    if (archive->name <= 0xff) {
        len = 1;
    } else if (archive->name <= 0xff00) {
        len = 2;
    } else {
        len = 3;
    }
    MI_CpuCopyBytes(archive, buffer, len);
    pos += len;
    MI_CpuCopyBytes(gFsDriveSeparator, buffer + pos, 2);
    FSi_SeekDirDirect(&ctx, dirId);
    if (fileId != NO_PATH_ID) {
        ctx.arg.readDir.entry = &entry;
        ctx.arg.readDir.skipName = 0;
        if (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK) {
            do {
                if (entry.isDirectory == 0 && entry.id.file.fileId == fileId) {
                    break;
                }
            } while (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK);
        }
        len = entry.nameLength + 1;
        MI_CpuCopyBytes(entry.name, buffer + size - len, len);
        size -= len;
    } else {
        buffer[size - 1] = 0;
        size--;
    }
    if (dirId != 0) {
        do {
            FSi_SeekDirDirect(&ctx, ctx.open.directory.parent);
            ctx.arg.readDir.entry = &entry;
            ctx.arg.readDir.skipName = 0;
            buffer[size - 1] = '/';
            size--;
            if (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK) {
                do {
                    if (entry.isDirectory != 0 && entry.id.dir.dirId == dirId) {
                        len = entry.nameLength;
                        MI_CpuCopyBytes(entry.name, buffer + size - len, len);
                        size -= len;
                        break;
                    }
                } while (FSi_TranslateCommand(&ctx, FS_COMMAND_READ_DIR) == FS_RESULT_OK);
            }
            dirId = ctx.open.directory.next.dirId;
        } while (dirId != 0);
    }
    return FS_RESULT_OK;
}
