#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_ConnectionMenuCursorLeft[];
extern const UiRectColumn gOv004_ConnectionMenuCursorTop[];
extern const UiRectColumn gOv004_ConnectionMenuCursorRight[];
extern const UiRectColumn gOv004_ConnectionMenuCursorBottom[];

void Ov004_ShowConnectionMenuCursor(void) {
    u32 i = gOv004_ConnectionMenuItem;
    if (i < 4) {
        Ov004_ShowCursor(gOv004_ConnectionMenuCursorLeft[i][0],
                         gOv004_ConnectionMenuCursorRight[i][0],
                         gOv004_ConnectionMenuCursorTop[i][0],
                         gOv004_ConnectionMenuCursorBottom[i][0]);
    } else {
        Ov004_ShowRowCursor(0, gOv004_ConnectionMenuCursorLeft[i][0],
                            gOv004_ConnectionMenuCursorRight[i][0],
                            gOv004_ConnectionMenuCursorTop[i][0]);
    }
}
