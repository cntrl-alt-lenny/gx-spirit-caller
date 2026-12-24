#include "../game/ov000_core.h"

int Ov000_IsButtonPressed(Ov000Button *button) {
    return button->state == BUTTON_PRESSED;
}
