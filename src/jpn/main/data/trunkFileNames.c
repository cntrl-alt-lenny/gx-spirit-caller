/* The file names of the trunk and the recipe list; trunk_file_names.h says how they are listed. */
#include "../../game/trunk_file_names.h"

#define FILE_NAME(member, text) text,
TrunkFileNames gPath_trunk_base01_LZ5bg = {
    {
#include "game/trunk_backgrounds_names.inc"
    },
    {
#include "game/trunk_sprites_names.inc"
    },
    {
#include "game/trunk_icons_names.inc"
    },
};
#undef FILE_NAME
