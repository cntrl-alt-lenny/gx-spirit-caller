#include "../game/ov000_core.h"

void Ov000_DrawButton(Ov000Button *button) {
    if (button->shown) {
        int (*draw)(Ov000Button *button) = button->draw;

        if (draw != 0) {
            draw(button);
        }
    }
}
