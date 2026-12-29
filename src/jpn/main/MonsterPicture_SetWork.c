#include "../game/card_properties.h"
#include "../game/card_data.h"

#include <nitro/mi.h>

void MonsterPicture_SetWork(MonsterPictures *files) {
    gCardData.pictures = files;
    Fill32(0, files, sizeof(*files));
}
