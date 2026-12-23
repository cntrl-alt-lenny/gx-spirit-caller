#include "../game/ov021_core.h"

extern void func_0200195c(int fonts, void *buffer, int size);   /* loads fonts, one bit for each */

/* First step: fonts and texts. */
int Ov021_LoadTexts(void) {
    func_0200195c(4, gOv021_FontBuffer, 0x80000);
    func_02001d48(data_02104e6c.language);
    func_0202ada4(gOv021_GameText);
    func_0202adc8(data_02104e6c.language);
    func_0202c01c(data_02104e6c.language);
    data_02103fcc.extraFrames = 0;
    gOv021_Credits.step = STEP_START;
    return 1;
}
