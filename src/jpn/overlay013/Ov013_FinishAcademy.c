#include "../game/ov013_core.h"

/* Last step: tells the next scene what was chosen and where, and frees everything. */
int Ov013_FinishAcademy(void) {
    AcademyWork *work = &gOv013_Work;

    Ov000_SetScriptMenuBack(0);
    gSharedState.result = 0;
    gSharedState.choice = 0;
    if (SysWork_GetNextScene() == 4) {
        Duelist_SetPosition(0, FX(216), FX(228));
        SysWork_SetArea(2);
    } else if (Ov000_GetMenuChoice() != 0) {
        gSharedState.result = work->place + 1;
        gSharedState.choice = Ov000_GetMenuChoice();
    }
    Ov013_FreeAcademy();
    return 1;
}
