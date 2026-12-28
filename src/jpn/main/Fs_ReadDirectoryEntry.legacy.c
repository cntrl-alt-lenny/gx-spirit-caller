#include "../game/file_system.h"

/* Reads the next entry of the directory: a length byte whose top bit marks a directory, the name,
 * and for a directory its number. With skipName the name is passed over, not read (Fs_BuildPath,
 * while it looks for a number). Returns FS_RESULT_FAILED at the end of the directory. */
int Fs_ReadDirectoryEntry(void *file) {
    FsFile *self = file;
    FsDirEntry *entry = self->arg.readDir.entry;
    FsTableCursor cursor;
    unsigned char header;
    unsigned short dirId;
    int result;

    cursor.archive = self->archive;
    cursor.offset = self->open.directory.next.position;
    result = FSi_ReadTable(&cursor, &header, 1);
    if (result != FS_RESULT_OK) {
        return result;
    }
    entry->nameLength = header & 0x7f;
    entry->isDirectory = (header >> 7) & 1;
    if (entry->nameLength == 0) {
        return FS_RESULT_FAILED;
    }
    if (self->arg.readDir.skipName == 0) {
        result = FSi_ReadTable(&cursor, entry->name, entry->nameLength);
        if (result != FS_RESULT_OK) {
            return result;
        }
        entry->name[entry->nameLength] = 0;
    } else {
        cursor.offset += entry->nameLength;
    }
    if (entry->isDirectory != 0) {
        result = FSi_ReadTable(&cursor, &dirId, 2);
        if (result != FS_RESULT_OK) {
            return result;
        }
        entry->id.dir.archive = self->archive;
        entry->id.dir.dirId = dirId & 0xfff;
        entry->id.dir.fileId = 0;
        entry->id.dir.position = 0;
    } else {
        entry->id.file.archive = self->archive;
        entry->id.file.fileId = self->open.directory.next.fileId;
        self->open.directory.next.fileId++;
    }
    self->open.directory.next.position = cursor.offset;
    return result;
}
