/* Guard animations selected by the detail and battle scripts. */
#include "../../game/script_objects.h"

extern char gPath_monplane_basic_guard_8_narc[];
extern char gFile_basic_guard_8_mdl_bin[];
extern char gFile_basic_guard_8_texanm_bin[];
extern char gPath_monplane_basic_guard_6_narc[];
extern char gFile_basic_guard_6_mdl_bin[];
extern char gFile_basic_guard_6_texanm_bin[];
extern char gPath_monplane_basic_guard_4_narc[];
extern char gFile_basic_guard_4_mdl_bin[];
extern char gFile_basic_guard_4_texanm_bin[];
extern char gPath_monplane_basic_guard_5_narc[];
extern char gFile_basic_guard_5_mdl_bin[];
extern char gFile_basic_guard_5_texanm_bin[];
extern char gPath_monplane_m4223_g_anm_narc[];
extern char gFile_m4223_g_anm_mdl_bin[];
extern char gFile_m4223_g_anm_texanm_bin[];
extern char gPath_monplane_m4772_g_anm_narc[];
extern char gFile_m4772_g_anm_mdl_bin[];
extern char gFile_m4772_g_anm_mdlanm_bin[];
extern char gFile_m4772_g_anm_texanm_bin[];
extern char gPath_monplane_m4880_g_anm_narc[];
extern char gFile_m4880_g_anm_mdl_bin[];
extern char gFile_m4880_g_anm_texanm_bin[];
extern char gPath_monplane_m4927_g_anm_narc[];
extern char gFile_m4927_g_anm_mdl_bin[];
extern char gFile_m4927_g_anm_mdlanm_bin[];
extern char gFile_m4927_g_anm_texanm_bin[];
extern char gPath_monplane_m5140_g_anm_narc[];
extern char gFile_m5140_g_anm_mdl_bin[];
extern char gFile_m5140_g_anm_mdlanm_bin[];
extern char gPath_monplane_m5553_g_anm_narc[];
extern char gFile_m5553_g_anm_mdl_bin[];
extern char data_020f0b16[];
extern char gFile_m5553_g_anm_texanm_bin[];
extern char gPath_monplane_m5697_g_anm_narc[];
extern char gFile_m5697_g_anm_mdl_bin[];
extern char gFile_m5697_g_anm_mdlanm_bin[];
extern char gFile_m5697_g_anm_texanm_bin[];
extern char gPath_monplane_m6181_g_anm_narc[];
extern char gFile_m6181_g_anm_mdl_bin[];
extern char gFile_m6181_g_anm_mdlanm_bin[];
extern char gPath_monplane_m6293_g_anm_narc[];
extern char gFile_m6293_g_anm_mdl_bin[];
extern char gFile_m6293_g_anm_mdlanm_bin[];
extern char gFile_m6293_g_anm_texanm_bin[];
extern char gPath_monplane_m6648_g_anm_narc[];
extern char gFile_m6648_g_anm_mdl_bin[];
extern char gFile_m6648_g_anm_mdlanm_bin[];
extern char gFile_m6648_g_anm_texanm_bin[];

ScriptModelData gMonplaneGuardModels[] = {
    { gPath_monplane_basic_guard_8_narc, gFile_basic_guard_8_mdl_bin, 0, 0, gFile_basic_guard_8_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_basic_guard_6_narc, gFile_basic_guard_6_mdl_bin, 0, 0, gFile_basic_guard_6_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_basic_guard_4_narc, gFile_basic_guard_4_mdl_bin, 0, 0, gFile_basic_guard_4_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_basic_guard_5_narc, gFile_basic_guard_5_mdl_bin, 0, 0, gFile_basic_guard_5_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m4223_g_anm_narc, gFile_m4223_g_anm_mdl_bin, 0, 0, gFile_m4223_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m4772_g_anm_narc, gFile_m4772_g_anm_mdl_bin, gFile_m4772_g_anm_mdlanm_bin, 0, gFile_m4772_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m4880_g_anm_narc, gFile_m4880_g_anm_mdl_bin, 0, 0, gFile_m4880_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m4927_g_anm_narc, gFile_m4927_g_anm_mdl_bin, gFile_m4927_g_anm_mdlanm_bin, 0, gFile_m4927_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m5140_g_anm_narc, gFile_m5140_g_anm_mdl_bin, gFile_m5140_g_anm_mdlanm_bin, 0, 0, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m5553_g_anm_narc, gFile_m5553_g_anm_mdl_bin, data_020f0b16, 0, gFile_m5553_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m5697_g_anm_narc, gFile_m5697_g_anm_mdl_bin, gFile_m5697_g_anm_mdlanm_bin, 0, gFile_m5697_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m6181_g_anm_narc, gFile_m6181_g_anm_mdl_bin, gFile_m6181_g_anm_mdlanm_bin, 0, 0, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m6293_g_anm_narc, gFile_m6293_g_anm_mdl_bin, gFile_m6293_g_anm_mdlanm_bin, 0, gFile_m6293_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_monplane_m6648_g_anm_narc, gFile_m6648_g_anm_mdl_bin, gFile_m6648_g_anm_mdlanm_bin, 0, gFile_m6648_g_anm_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
};
