#include "ov004_wifi.h"

/* Brightens the screen behind the window again, then removes the window. */
void func_ov004_021f9e74(UiTask *task, void *arg) {
    data_ov004_022939e4->brightness++;
    func_0208e254(UI_REG_BLDCNT, data_ov004_022939e4->brightness);
    if (data_ov004_022939e4->brightness >= 0) {
        func_ov004_0220086c(task, func_ov004_021f9dc0);
    }
}
