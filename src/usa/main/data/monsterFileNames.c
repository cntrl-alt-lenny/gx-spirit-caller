/* The file names of the monster planes; monster_file_names.h says how they are listed. */
#include "../../game/monster_file_names.h"

#define FILE_NAME(member, text) text,
MonsterFileNames gPath_monplane_m4007_anm_narc = {
    {
#include "game/monster_planes_names.inc"
    },
    {
#include "game/monster_guards_names.inc"
    },
    {
#include "game/monster_float_names.inc"
    },
};
#undef FILE_NAME
