#include "ov004_setup_dialog.h"
#include "ov004_setup_fade.h"

/* Brightens the screen behind the window again, then removes the window. */
void func_ov004_021fa0d4(UiTask *task, void *arg) {
    data_ov004_02293c44->brightness++;
    func_0208e254(UI_REG_BLDCNT, data_ov004_02293c44->brightness);
    if (data_ov004_02293c44->brightness >= 0) {
        func_ov004_02200acc(task, func_ov004_021fa020);
    }
}
