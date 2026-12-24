#include "../game/ov000_story.h"

void Ov000_ScrollUp(Ov000Curve *bar) {
    if (bar->value != 0) {
        bar->value--;
    }
}
