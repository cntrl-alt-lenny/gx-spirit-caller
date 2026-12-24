#include "../game/ov006_core.h"

int Ov006_SetInfoOwned(PackInfo *info, int owned) {
    info->owned = owned;
    return 1;
}
