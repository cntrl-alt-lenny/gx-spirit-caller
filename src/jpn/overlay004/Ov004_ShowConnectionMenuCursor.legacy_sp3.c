#include "ov004_wifi.h"

const UiRect gOv004_ConnectionMenuCursorRects[] = {
    { 6, 30, 70, 72 },
    { 88, 30, 152, 72 },
    { 170, 30, 234, 72 },
    { 6, 118, 234, 146 },
    { 9, 84, 67, 112 },
    { 91, 84, 149, 112 },
    { 173, 84, 231, 112 },
};

void Ov004_ShowConnectionMenuCursor(void) {
    u32 i = gOv004_ConnectionMenuItem;
    if (i < 4) {
        Ov004_ShowCursor(gOv004_ConnectionMenuCursorRects[i].left,
                         gOv004_ConnectionMenuCursorRects[i].right,
                         gOv004_ConnectionMenuCursorRects[i].top,
                         gOv004_ConnectionMenuCursorRects[i].bottom);
    } else {
        Ov004_ShowRowCursor(0, gOv004_ConnectionMenuCursorRects[i].left,
                            gOv004_ConnectionMenuCursorRects[i].right,
                            gOv004_ConnectionMenuCursorRects[i].top);
    }
}
