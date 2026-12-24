/* USA: sprites is at 0x02211230, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_DrawConsolesButton(void) {
    Ov004_DrawSprite(&gOv004_Scene.sprites, ENGINE_SUB, 36, 3, 2,
                     ((gOv004_Scene.pressed > 0) ? 1 : 0) + 9);
    Ov004_DrawConsolesText(50, 10, 0, 3, 128);
    if (gOv004_Scene.cursor >= 0) {
        return;
    }
    Ov004_DrawConsolesCursor(36, 3, 157, 26);
}
