#include "../game/ov000_core.h"

void Ov000_SetButtonChosen(Ov000Button *button, u32 chosen) {
    button->chosen = chosen;
    button->state = BUTTON_IDLE;
}
