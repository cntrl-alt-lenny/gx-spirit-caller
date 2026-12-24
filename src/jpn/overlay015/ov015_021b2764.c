#include "../game/ov015_core.h"

void Ov015_ClearButton(TouchButton *button) {
    Fill32(0, button, sizeof(TouchButton));
}
