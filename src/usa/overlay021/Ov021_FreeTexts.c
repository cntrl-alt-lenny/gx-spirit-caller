#include "../game/ov021_core.h"

/* These undo Ov021_LoadTexts. */

/* Last step: frees the texts and forgets the fonts. */
int Ov021_FreeTexts(void) {
    func_0202c158();
    func_0202aeec();
    func_02001b84();
    func_020068fc();
    gOv021_Credits.step = STEP_END;
    return 1;
}
