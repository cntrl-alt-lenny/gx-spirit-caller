#include "../game/ov006_core.h"

int Ov006_UpdatePackInfo(PackInfo *info) {
    if (Ov006_HasMorePackText(info) != 0 && (gKeys.pressed & KEY_Y)) {
        Ov006_TurnPackTextPage(info);
    }
    info->frame++;
    return 1;
}
