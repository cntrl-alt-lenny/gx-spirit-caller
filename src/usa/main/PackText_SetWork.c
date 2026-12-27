#include "../game/card_data.h"

#include <nitro/mi.h>

void PackText_SetWork(PackFiles *files) {
    gCardData.packs = files;
    Fill32(0, files, sizeof(*files));
}
