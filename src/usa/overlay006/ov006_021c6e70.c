#include "../game/ov006_core.h"

int Ov006_SetInfoPercent(PackInfo *info, int perMille) {
    info->perMille = perMille;
    return 1;
}
