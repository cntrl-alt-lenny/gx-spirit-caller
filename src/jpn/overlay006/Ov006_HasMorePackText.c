#include "../game/ov006_core.h"

int Ov006_HasMorePackText(PackInfo *info) {
    return info->isShown && info->hasMoreText;
}
