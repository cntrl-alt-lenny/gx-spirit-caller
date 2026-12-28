#include "../game/ov011_core.h"

void Ov011_OnVBlank(void) {
    Ov000_SendGraphics();
    Ov000_SendPortraits();
    Ov011_LoadHighlight();
    Ov011_RunVBlankStub();
}
