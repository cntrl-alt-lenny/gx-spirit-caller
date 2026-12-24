#include "../game/ov010_core.h"

void Ov010_ClearButton(TouchButton *button) {
    Fill32(0, button, sizeof(TouchButton));
}
