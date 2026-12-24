#include "game/ov012_core.h"

void Ov012_OnVBlank(void) {
    func_ov000_021b0b44();
    func_ov000_021b2420();
    Ov012_LoadHighlight();
}
