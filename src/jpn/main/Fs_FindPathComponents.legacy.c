#include <nitro/types.h>
#include <nitro/fs_inner.h>
#include "../game/file_system.h"

typedef struct {
    FsDirPosition start;
    const unsigned char *path;
    int directory;
    void *out;
} FindRequest;

extern void FSi_SeekDirDirect(void *file, s32 dirId);
extern int FSi_StrNICmp(const unsigned char *a, const unsigned char *b, unsigned int n);

static inline int isNameChar(int c) {
    int result = 0;

    if (c != 0 && c != '/' && c != '\\') {
        result = 1;
    }
    return result;
}

int Fs_FindPathComponents(void *file) {
    FsFile *self = file;
    FsDirEntry entry;
    const unsigned char *path = ((FindRequest *)&self->arg)->path;
    int directory = ((FindRequest *)&self->arg)->directory;
    int needDirectory;
    int length;

    FSi_TranslateCommand(self, FS_COMMAND_SEEK_DIR);
    for (; *path; path += *path != 0) {
        for (length = 0; isNameChar(needDirectory = path[length]); length++) {}
        if (needDirectory != 0 || directory != 0) {
            needDirectory = 1;
        }
        if (length == 0) {
            return FS_RESULT_FAILED;
        }
        if (path[0] == '.') {
            if (length == 1) {
                path++;
                continue;
            }
            if ((length == 2) & (path[1] == '.')) {
                if (self->open.directory.next.dirId != 0) {
                    FSi_SeekDirDirect(self, self->open.directory.parent);
                }
                path += 2;
                continue;
            }
        }
        if (length > (int)sizeof(entry.name) - 1) {
            return FS_RESULT_FAILED;
        }
        self->arg.readDir.entry = &entry;
        self->arg.readDir.skipName = 0;
        for (;;) {
            if (FSi_TranslateCommand(self, FS_COMMAND_READ_DIR) != FS_RESULT_OK) {
                return FS_RESULT_FAILED;
            }
            if (needDirectory != entry.isDirectory) {
                continue;
            }
            if (length != entry.nameLength) {
                continue;
            }
            if (FSi_StrNICmp(path, (const unsigned char *)entry.name, length) != 0) {
                continue;
            }
            break;
        }
        if (needDirectory != 0) {
            self->arg.seekDir = entry.id.dir;
            path += length;
            FSi_TranslateCommand(self, FS_COMMAND_SEEK_DIR);
        } else {
            if (directory != 0) {
                return FS_RESULT_FAILED;
            }
            *(FsFileId *)((FindRequest *)&self->arg)->out = *(FsFileId *)&entry.id.file;
            return FS_RESULT_OK;
        }
    }
    {
        int result;

        if (directory == 0) {
            result = FS_RESULT_FAILED;
        } else {
            *(FsDirPosition *)((FindRequest *)&self->arg)->out = self->open.directory.next;
            result = FS_RESULT_OK;
        }
        return result;
    }
}

