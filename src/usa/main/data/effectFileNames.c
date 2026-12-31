/* The file names of the duel's effects, scenes and result pictures; effect_file_names.h says how
 * they are listed. */
#include "../../game/effect_file_names.h"

#define FILE_NAME(member, text) text,
EffectFileNames gPath_effect_e0000_narc = {
    {
#include "game/effect_model_names.inc"
    },
    {
#include "game/effect_magic_names.inc"
    },
    {
#include "game/effect_scenes_names.inc"
    },
    {
#include "game/effect_results_names.inc"
    },
};
#undef FILE_NAME
