#include "../game/ov021_core.h"

extern void func_02005688(void);        /* reads the keys */
extern void func_02005f10(void);        /* reads the touch screen */

/* Third step: the roll and the game of pairs, until the roll is over. After a slow frame it
 * updates more than once, and draws once. */
int Ov021_RunCredits(void) {
    int finished = 0;
    int i = 0;
    SharedState *scene = &data_02103fcc;

    if (scene->extraFrames >= 0) {
        do {
            if (i > 0) {
                func_02005688();
                func_02005f10();
                scene->frame += 1;
            }
            if (Ov021_UpdateStaffRoll(&gOv021_StaffRoll) != 0) {
                finished = 1;
            }
            Ov021_UpdatePairGame(&gOv021_PairGame);
            Ov021_UpdateScripts();
            i++;
        } while (i <= scene->extraFrames);
    }
    Ov021_DrawStaffRoll(&gOv021_StaffRoll);
    Ov021_DrawPairGame(&gOv021_PairGame);
    Ov021_DrawScripts();
    if (finished != 0) {
        gOv021_Credits.step = STEP_FINISH;
    }
    return finished;
}
