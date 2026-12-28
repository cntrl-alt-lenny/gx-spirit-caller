#include "../game/file_system.h"

/* Gives an archive its own function and the commands it gets; with no function or no commands it
 * has neither. */
void FS_SetArchiveProc(FSArchive *archive, FsArchiveProc *proc, unsigned int modeBits) {
    if (modeBits == 0) {
        proc = 0;
    } else if (proc == 0) {
        modeBits = 0;
    }
    archive->procHandler = (void *)proc;
    archive->modeBits = modeBits;
}
