/* Card and icon sprites for the list scripts. */
#include "../../game/script_objects.h"
#include "../../game/trunk_file_names.h"

#define FILES gPath_trunk_base01_LZ5bg

ScriptSpriteData gRecipeListSprites[] = {
    { FILES.sprites.cardPicture, 1, 2, 0, 0, 0, { 0, 0, 0 }, 0x5 },
    { FILES.sprites.cardPicture, 1, 2, 0, 0, 0, { 0, 0, 0 }, 0x9 },
    { FILES.icons.wlIcons, 1, 1, 0, 128000, 1024, { 0, 0, 0 }, 0x1 },
    { FILES.icons.wfIcons, 1, 1, 0, 128000, 1024, { 0, 0, 0 }, 0x1 },
};
