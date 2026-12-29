#include "../game/ov012_core.h"

void Ov012_OnVBlank(void) {
    Ov000_SendGraphics();
    Ov000_SendPortraitPalettes();
    Ov012_LoadHighlight();
}
