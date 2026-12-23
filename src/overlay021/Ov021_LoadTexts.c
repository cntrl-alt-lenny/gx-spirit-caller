#include "game/ov021_core.h"

extern void func_0200197c(int fonts, void *buffer, int size);   /* loads fonts, one bit for each */

/* First step: fonts and texts. */
int Ov021_LoadTexts(void) {
    func_0200197c(4, gOv021_FontBuffer, 0x80000);
    func_02001d68(data_02104f4c.language);
    func_0202adf8(gOv021_GameText);
    func_0202ae1c(data_02104f4c.language);
    func_0202c070(data_02104f4c.language);
    data_021040ac.extraFrames = 0;
    gOv021_Credits.step = STEP_START;
    return 1;
}
