#include "ov004_wifi.h"

/* Darkens the screen behind the window, then slides the window in. */
void func_ov004_021fa55c(UiTask *task, void *arg) {
    data_ov004_022939e4->brightness--;
    func_0208e254(UI_REG_BLDCNT, data_ov004_022939e4->brightness);
    if (data_ov004_022939e4->brightness <= DIALOG_DIMMED) {
        func_ov004_0220086c(task, func_ov004_021fa478);
    }
}
