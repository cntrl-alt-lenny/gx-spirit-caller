#include "ov004_wifi.h"

extern u8 gOv004_AccessPointCursor;
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_AccessPointCursorLeft[];
extern const UiRectColumn gOv004_AccessPointCursorTop[];
extern const UiRectColumn gOv004_AccessPointCursorRight[];

void Ov004_ShowAccessPointCursor(void) {
    u32 i =gOv004_AccessPointCursor;
    Ov004_ShowRowCursor(i < 4 ? 2 : 3, gOv004_AccessPointCursorLeft[i][0],
                        gOv004_AccessPointCursorRight[i][0], gOv004_AccessPointCursorTop[i][0]);
}
