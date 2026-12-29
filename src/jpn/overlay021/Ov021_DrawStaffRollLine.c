#include "../game/ov021_core.h"

#define ROW_SIZE 0x780              /* bytes: 30 by 2 tiles */

/* Draws a line of the credits, centred, in a row of the layer; -1 only clears the row. */
int Ov021_DrawStaffRollLine(StaffRoll *roll, int row, int line) {
    int place = row % ROLL_ROWS;
    char *tiles = G2S_GetBG3CharPtr() + 2 * TILE_SIZE;

    Text_InitArea(&roll->text, 30, 32);
    Text_SetWidthModeForLanguage(LANGUAGE_JAPANESE);
    MIi_CpuClearFast(0, tiles + place * ROW_SIZE, ROW_SIZE);
    if (line < 0) {
        return 1;
    }
    {
        int text = gOv021_RollLines[line];
        int x;
        char *string;

        if (text < 0) {
            return 1;
        }
        string = (gSharedState.version == 0 ? gOv021_RollTextsJapanese
                                             : gOv021_RollTextsEnglish)[text];
        x = 120 - Text_GetWidth(string, ROLL_FONT) / 2;
        if (x < 1) {
            x = 1;
        }
        Text_DrawWithOutline(&roll->text, string, tiles, x, place * 16 + 1, ROLL_FONT);
        return 1;
    }
}
