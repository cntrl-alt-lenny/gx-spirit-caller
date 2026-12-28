#include "ov004_wifi.h"

extern u8 gOv004_AccessPointCursor;
const UiRect gOv004_AccessPointCursorRects[] = {
    { 4, 46, 219, 63 },
    { 4, 74, 219, 91 },
    { 4, 102, 219, 119 },
    { 4, 130, 219, 147 },
    { 130, 24, 240, 44 },
};

void Ov004_ShowAccessPointCursor(void) {
    u32 i = gOv004_AccessPointCursor;
    Ov004_ShowRowCursor(i < 4 ? 2 : 3, gOv004_AccessPointCursorRects[i].left,
                        gOv004_AccessPointCursorRects[i].right, gOv004_AccessPointCursorRects[i].top);
}
