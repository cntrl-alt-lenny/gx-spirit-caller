#include "../game/ov000_core.h"

void Ov000_ClearButtonChosen(Ov000Button *button) {
    button->chosen = 0;
    button->cleared = 1;
}
