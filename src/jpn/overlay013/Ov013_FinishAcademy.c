#include "../game/ov013_core.h"

/* Last step: tells the next scene what was chosen and where, and frees everything. */
int Ov013_FinishAcademy(void) {
    AcademyWork *work = &gOv013_Work;

    func_ov000_021b20ac(0);
    data_02103fcc.result = 0;
    data_02103fcc.choice = 0;
    if (func_02018b14() == 4) {
        func_02018e54(0, FX(216), FX(228));
        func_0201912c(2);
    } else if (func_ov000_021ae3a0() != 0) {
        data_02103fcc.result = work->place + 1;
        data_02103fcc.choice = func_ov000_021ae3a0();
    }
    Ov013_FreeAcademy();
    return 1;
}
