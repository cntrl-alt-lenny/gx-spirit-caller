#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#pragma pool_strings on

char gPath_logo_konamilogo256_LZ5bg[] = "/logo/konamilogo256.LZ5bg";
static char staff[][sizeof("/credit/staff_01.LZ5bg")] = {
    "/credit/staff_01.LZ5bg",
    "/credit/staff_02.LZ5bg",
    "/credit/staff_03.LZ5bg",
    "/credit/staff_04.LZ5bg",
    "/credit/staff_05.LZ5bg",
    "/credit/staff_06.LZ5bg",
    "/credit/staff_07.LZ5bg",
    "/credit/staff_08.LZ5bg",
    "/credit/staff_09.LZ5bg",
    "/credit/staff_10.LZ5bg",
    "/credit/staff_11.LZ5bg",
};

__declspec(align(16)) ScriptBackgroundData gStaffRollBackgrounds[] = {
    { gPath_logo_konamilogo256_LZ5bg, 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 1 },
    { staff[0], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[1], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[2], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[3], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[4], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[5], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[6], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[7], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[8], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[9], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
    { staff[10], 1, 0, 0, 0x8000, 0, { 0, 0, 0 }, 3 },
};
