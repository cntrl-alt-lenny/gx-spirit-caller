#include "ov004_setup_dialog.h"
#include "ov004_setup_fade.h"

/* Darkens the screen behind the window, then slides the window in. */
void func_ov004_021fa7bc(UiTask *task, void *arg) {
    data_ov004_02293c44->brightness--;
    func_0208e254(UI_REG_BLDCNT, data_ov004_02293c44->brightness);
    if (data_ov004_02293c44->brightness <= DIALOG_DIMMED) {
        func_ov004_02200acc(task, func_ov004_021fa6d8);
    }
}
