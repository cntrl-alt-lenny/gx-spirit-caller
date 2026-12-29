/* In the ROM the cell and animation paths precede the picture and palette paths. */
#include "../../game/staff_roll_end.h"

#pragma pool_strings on

char gPath_credit_the_end_LZncer[] = "/credit/the_end.LZncer";
char gStaffRollTheEndPaths_Animation[] = "/credit/the_end.LZnanr";
static char pictureAndPalettePaths[][sizeof("/credit/the_end.LZncgr")] = {
    "/credit/the_end.LZncgr",
    "/credit/the_end.LZnclr",
};


__declspec(align(16)) StaffRollEndSprite gStaffRollTheEndSpriteDesc = {
    { pictureAndPalettePaths[0], pictureAndPalettePaths[1], gPath_credit_the_end_LZncer, gStaffRollTheEndPaths_Animation, 0, 1 },
};
