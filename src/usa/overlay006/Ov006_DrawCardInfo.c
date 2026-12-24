#include "../game/ov006_core.h"

int Ov006_DrawCardInfo(CardInfo *info) {
    if (info->isShown) {
        CardText_Draw();
    }
    return 1;
}
