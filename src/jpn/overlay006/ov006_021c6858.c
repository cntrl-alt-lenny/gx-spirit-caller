#include "../game/ov006_core.h"

int Ov006_InitCardInfo(CardInfo *info) {
    Fill32(0, &gOv006_CardInfo, sizeof(CardInfo));
    info->card = 0;
    return 1;
}
