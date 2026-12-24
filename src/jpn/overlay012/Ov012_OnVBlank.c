#include "../game/ov012_core.h"

void Ov012_OnVBlank(void) {
    func_ov000_021b0a58();
    func_ov000_021b2334();
    Ov012_LoadHighlight();
}
