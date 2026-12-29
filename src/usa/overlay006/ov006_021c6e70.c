#include "../game/ov006_core.h"

int Ov006_SetInfoPerMille(PackInfo *info, int perMille) {
    info->perMille = perMille;
    return 1;
}
