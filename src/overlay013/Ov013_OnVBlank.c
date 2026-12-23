#include "game/ov013_core.h"

/* Called at the vertical blank: what cannot be written while the screen is drawn. */
void Ov013_OnVBlank(void) {
    func_ov000_021b0b44();
    func_ov000_021b2420();
    Ov013_LoadNewBackground();
}
