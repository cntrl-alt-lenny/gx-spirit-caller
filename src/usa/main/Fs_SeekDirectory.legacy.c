#include "../game/file_system.h"

typedef struct {
    unsigned int offset;
    unsigned short firstFile, parent;
} DirectoryTableEntry;

int Fs_SeekDirectory(void *file) {
    FsFile *self = file;
    FSArchive *archive = self->archive;
    FsDirPosition *src = &self->arg.seekDir;
    DirectoryTableEntry entry;
    FsTableCursor cursor;
    int result;

    cursor.archive = archive;
    cursor.offset = (unsigned int)archive->region2Ptr + src->dirId * 8;
    result = FSi_ReadTable(&cursor, &entry, sizeof(entry));
    if (result == FS_RESULT_OK) {
        self->open.directory.next = *src;
        if (src->fileId == 0 && src->position == 0) {
            self->open.directory.next.fileId = entry.firstFile;
            self->open.directory.next.position = (unsigned int)archive->region2Ptr + entry.offset;
        }
        self->open.directory.parent = entry.parent & 0xfff;
    }
    return result;
}
