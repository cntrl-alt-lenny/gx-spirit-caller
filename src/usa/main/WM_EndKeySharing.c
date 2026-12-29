#include "../game/wm_operations.h"

struct WmDataSharing;

int WM_EndKeySharing(struct WmDataSharing *p) {
    return WM_EndDataSharing(p);
}
