#include "../game/ov004_core.h"

void Ov004_DrawOldGameReturn(void) {
    Ov004_DrawSprite(&gOv004_Scene.sprites, ENGINE_SUB, 224, 164, 1, Ov004_ReadOldGameReturn());
}
