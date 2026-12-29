#include "../game/wm_operations.h"

struct WmDataSharing;

int WM_StartKeySharing(struct WmDataSharing *sharing, int port) {
    return WM_StartDataSharing(sharing, port, 0xffff, 2, 1);
}
