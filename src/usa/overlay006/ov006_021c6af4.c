#include "../game/ov006_core.h"

int Ov006_InitPackInfo(PackInfo *info) {
    Fill32(0, &gOv006_PackInfo, sizeof(PackInfo));
    info->pack = 0;
    return 1;
}
