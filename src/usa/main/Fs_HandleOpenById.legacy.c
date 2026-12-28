#include <nitro/fs_inner.h>
#include "../game/file_system.h"

/* Looks up where a file lies in the file table and opens that range. */
int Fs_HandleOpenById(void *file) {
    FsFile *self = file;
    FSArchive *archive = self->archive;
    unsigned int fileId = self->arg.openById.fileId;

    if (fileId * 8 >= archive->region1Size) {
        return FS_RESULT_FAILED;
    }
    {
        unsigned int entry[2]; /* top and bottom */
        FsTableCursor cursor;
        int result;

        cursor.archive = archive;
        cursor.offset = (unsigned int)archive->region1Ptr + fileId * 8;
        result = FSi_ReadTable(&cursor, entry, sizeof(entry));
        if (result != FS_RESULT_OK) {
            return result;
        }
        self->arg.openDirect.top = entry[0];
        self->arg.openDirect.bottom = entry[1];
        self->arg.openDirect.id = fileId;
    }
    return FSi_TranslateCommand(self, FS_COMMAND_OPEN_DIRECT);
}
