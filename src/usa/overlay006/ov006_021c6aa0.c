#include "../game/ov006_core.h"

int Ov006_SetInfoUnknown(CardInfo *info, int unknown) {
    info->isUnknown = unknown;
    info->viewChanged = 1;
    return 1;
}
