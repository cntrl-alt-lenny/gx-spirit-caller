#include "../game/file_system.h"

int FS_StopOverlay(FsOverlayInfo *x) {
    FS_EndOverlay(x);
    return 1;
}
