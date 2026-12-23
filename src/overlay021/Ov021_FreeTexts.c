#include "game/ov021_core.h"

/* These undo Ov021_LoadTexts. */

/* Last step: frees the texts and forgets the fonts. */
int Ov021_FreeTexts(void) {
    func_0202c1ac();
    func_0202af40();
    func_02001ba4();
    func_02006918();
    gOv021_Credits.step = STEP_END;
    return 1;
}
