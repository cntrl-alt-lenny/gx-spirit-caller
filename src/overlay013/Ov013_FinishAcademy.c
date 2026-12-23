#include "game/ov013_core.h"

/* Last step: tells the next scene what was chosen and where, and frees everything. */
int Ov013_FinishAcademy(void) {
    AcademyWork *work = &gOv013_Work;

    func_ov000_021b2198(0);
    data_021040ac.result = 0;
    data_021040ac.choice = 0;
    if (func_02018b48() == 4) {
        func_02018e88(0, FX(216), FX(228));
        func_02019160(2);
    } else if (func_ov000_021ae4ac() != 0) {
        data_021040ac.result = work->place + 1;
        data_021040ac.choice = func_ov000_021ae4ac();
    }
    Ov013_FreeAcademy();
    return 1;
}
