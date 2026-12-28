#include "../game/pda_screen.h"

/* The last button of the menu. The padding makes the size a multiple of 4; ov017_core.h declares
 * the button without it, so this file does not include that header. */
struct {
    Button button;
    u16 pad0a;
} gOv017_BackButton = { { 228, 165, 26, 26, 2, 1 }, 0 };
