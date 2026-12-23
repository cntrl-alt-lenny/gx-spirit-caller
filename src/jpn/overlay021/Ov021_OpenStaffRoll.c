#include "../game/ov021_core.h"

extern u32 data_020c7810[];             /* the script of the roll */

/* Starts the script and draws the first line. */
int Ov021_OpenStaffRoll(StaffRoll *roll) {
    roll->lineCount = ROLL_LINES;
    roll->nextLine = 0;
    roll->nextRow = 0;
    roll->scroll = 192;
    roll->scrollTimer = 0;
    roll->scrolledPixels = 0;
    roll->frames = 0;
    roll->framesAfterLines = 0;
    roll->script = func_02021174(data_020c7810);
    func_02021428(roll->script);
    func_0202165c((void *)func_0202160c(roll->script, OBJECT_BACKGROUND, 0), VALUE_FLAGS, 1);
    Ov021_ShowStaffRoll(roll, 1);
    Ov021_InitStaffRollLayer(roll);
    {
        int line = roll->nextLine;
        int row;

        roll->nextLine = line + 1;
        row = roll->nextRow;
        roll->nextRow = row + 1;
        Ov021_DrawStaffRollLine(roll, row, line);
    }
    return 1;
}
