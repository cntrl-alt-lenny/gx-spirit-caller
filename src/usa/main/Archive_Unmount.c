/* Returning a literal zero preserves the extra move on failure. */

#include "../game/file_system.h"

struct FSArchive;

int Archive_Unmount(void *self) {
    if (FS_UnloadArchive(self) == 0) {
        return 0;
    }
    FS_ReleaseArchiveName(self);
    return 1;
}
