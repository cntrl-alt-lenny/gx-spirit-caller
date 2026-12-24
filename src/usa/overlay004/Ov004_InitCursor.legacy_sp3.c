#include "ov004_wifi.h"

void Ov004_InitCursor(void) {
    gOv004_Cursor = Ov004_AllocCleared(CURSOR_PARTS * sizeof(UiSprite *), 4);
}
