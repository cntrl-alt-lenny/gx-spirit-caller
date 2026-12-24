#include "../game/ov006_core.h"

int Ov006_SetInfoSecondView(CardInfo *info, int second) {
    info->isSecondView = second;
    info->viewChanged = 1;
    return 1;
}
