#include "../game/ov000_core.h"

void Ov000_SetButtonDraw(Ov000Button *button, int (*draw)(Ov000Button *button)) {
    button->draw = draw;
}
