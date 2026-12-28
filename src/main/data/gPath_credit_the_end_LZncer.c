/* In the ROM the cell and animation paths precede the picture and palette paths. */
#include "game/staff_roll_end.h"

#pragma pool_strings on

static char pictureAndPalettePaths[][sizeof("/credit/the_end.LZncgr")] = {
    "/credit/the_end.LZncgr",
    "/credit/the_end.LZnclr",
};
static char cellPaths[][sizeof("/credit/the_end.LZncer")] = {
    "/credit/the_end.LZncer",
    "/credit/the_end.LZnanr",
};

__declspec(align(16)) StaffRollEndSprite gStaffRollTheEndSpriteDesc = {
    { pictureAndPalettePaths[0], pictureAndPalettePaths[1], cellPaths[0], cellPaths[1], 0, 1 },
};
