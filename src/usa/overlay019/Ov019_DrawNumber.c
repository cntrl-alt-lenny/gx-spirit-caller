#include "../game/ov019_core.h"

/* Draws a number of two digits into the tiles of a sprite of 16 x 16 pixels. */
void Ov019_DrawNumber(char *tiles, int number) {
    char buffer[4 * TILE_SIZE];
    char text[8];
    int x = 0;

    MIi_CpuClearFast(0, buffer, sizeof(buffer));
    /* The digit 1 is narrow. */
    if (number / 10 == 1 || number % 10 == 1) {
        x = 1;
    }
    OS_SPrintf(text, gOv019_NumberFormat, number);
    func_02001cec(&data_02102bb0, 2, 2);
    func_02004f3c(&data_02102bb0, text, buffer, x, 2, 10);
    MIi_CpuCopyFast(buffer, tiles, sizeof(buffer));
}
