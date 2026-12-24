#include "../game/ov006_core.h"

int Ov006_SetInfoAllCards(PackInfo *info, int isAllCards) {
    info->isAllCards = isAllCards;
    return 1;
}
