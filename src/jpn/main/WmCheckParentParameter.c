#include "../game/wm_operations.h"
#include "../game/wireless_library.h"

int WmCheckParentParameter(WmParentParameter *p) {
    if (p->beaconInfoSize > 0x70) {
        return 0;
    }
    if (p->beaconInterval < 0xa || p->beaconInterval > 0x3e8) {
        return 0;
    }
    if (p->channel < 1 || p->channel > 0xe) {
        return 0;
    }
    return 1;
}
