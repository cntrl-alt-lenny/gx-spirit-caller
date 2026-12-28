#include "../game/file_system.h"

extern int FS_LoadOverlayInfo(FsOverlayInfo *info, int processor, unsigned int id);
extern int FS_StopOverlay(FsOverlayInfo *info);

int FS_UnloadOverlay(int target, int id) {
    FsOverlayInfo info;
    if (FS_LoadOverlayInfo(&info, target, id) == 0 || FS_StopOverlay(&info) == 0) {
        return 0;
    }
    return 1;
}
