#include "ov004_wifi.h"

#define REG_BG0OFS (*(volatile u32 *)0x04000010)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define BGOFS_Y_MASK 0x1ff0000
#define BGOFS_Y_SHIFT 16

#define LIST_TOP 50

extern int func_0208bd88(int dividend, int divisor);

/* Has the background of the rows follow them when the list has scrolled. */
void func_ov004_021ecc38(UiTask *task, void *arg) {
    int y;

    if (!data_ov004_02293bb4->scrolled) {
        return;
    }
    y = func_0208bd88(data_ov004_02293bb0, NETWORK_ROW_HEIGHT) - LIST_TOP;
    REG_BG0OFS = y << BGOFS_Y_SHIFT & BGOFS_Y_MASK;
    REG_BG2OFS = y << BGOFS_Y_SHIFT & BGOFS_Y_MASK;
    data_ov004_02293bb4->scrolled = FALSE;
}
