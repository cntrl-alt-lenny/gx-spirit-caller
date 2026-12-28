#include "../game/ov012_core.h"

int (*const gOv012_ButtonCallbacks[BUTTONS])(Ov000Button *button) = { Ov012_DrawMailButton };
