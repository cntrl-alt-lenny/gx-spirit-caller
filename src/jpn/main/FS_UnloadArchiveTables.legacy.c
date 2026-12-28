#include "../game/file_system.h"

extern int FS_ResumeArchive(FSArchive *archive);
extern int FS_SuspendArchive(FSArchive *archive);

/* Goes back to reading the tables from the image. Returns the buffer that FS_LoadArchiveTables was
 * given, or 0 when the tables were not loaded. */
void *FS_UnloadArchiveTables(FSArchive *self) {
    void *result = 0;
    int active = (self->flags & FS_ARCHIVE_LOADED) ? 1 : 0;

    if (active != 0) {
        int acquired = FS_SuspendArchive(self);
        int pending = (self->flags & FS_ARCHIVE_TABLES_IN_MEMORY) ? 1 : 0;

        if (pending != 0) {
            self->flags &= ~FS_ARCHIVE_TABLES_IN_MEMORY;
            result = self->tableBuffer;
            self->tableBuffer = 0;
            self->region1Ptr = (void *)self->fatOffset;
            self->region2Ptr = (void *)self->nameOffset;
            self->callbackC = self->callbackA;
        }
        if (acquired) {
            FS_ResumeArchive(self);
        }
    }
    return result;
}
