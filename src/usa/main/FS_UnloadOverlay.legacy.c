#include "../game/file_system.h"

int FS_UnloadOverlay(int target, int id) {
    FsOverlayInfo info;
    if (FS_LoadOverlayInfo(&info, target, id) == 0 || FS_StopOverlay(&info) == 0) {
        return 0;
    }
    return 1;
}
