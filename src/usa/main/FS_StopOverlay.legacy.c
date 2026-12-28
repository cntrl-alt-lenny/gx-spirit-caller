#include "../game/file_system.h"

extern void FS_EndOverlay(FsOverlayInfo *range);

int FS_StopOverlay(FsOverlayInfo *x) {
    FS_EndOverlay(x);
    return 1;
}
