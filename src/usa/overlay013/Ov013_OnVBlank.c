#include "../game/ov013_core.h"

/* Called at the vertical blank: what cannot be written while the screen is drawn. */
void Ov013_OnVBlank(void) {
    Ov000_SendGraphics();
    Ov000_SendPortraits();
    Ov013_LoadNewBackground();
}
