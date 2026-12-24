#include "../game/ov021_core.h"

/* These undo Ov021_LoadTexts. */

/* Last step: frees the texts and forgets the fonts. */
int Ov021_FreeTexts(void) {
    GameText_Free();
    CardData_Free();
    Text_FreeFonts();
    Memory_FreeGroups();
    gOv021_Credits.step = STEP_END;
    return 1;
}
