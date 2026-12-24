#include "ov004_wifi.h"

#define BGOFS_Y_MASK 0x1ff0000
#define BGOFS_Y_SHIFT 16

#define LIST_TOP 50

/* Has the background of the rows follow them when the list has scrolled. */
void Ov004_SendAccessPointScroll(UiTask *task, void *arg) {
    int y;

    if (!gOv004_AccessPoints->scrolled) {
        return;
    }
    y = FX_ModS32(gOv004_AccessPointScroll, NETWORK_ROW_HEIGHT) - LIST_TOP;
    REG_BG0OFS = y << BGOFS_Y_SHIFT & BGOFS_Y_MASK;
    REG_BG2OFS = y << BGOFS_Y_SHIFT & BGOFS_Y_MASK;
    gOv004_AccessPoints->scrolled = FALSE;
}
