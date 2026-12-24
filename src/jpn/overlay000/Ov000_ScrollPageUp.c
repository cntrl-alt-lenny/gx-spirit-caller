#include "../game/ov000_story.h"

void Ov000_ScrollPageUp(Ov000Curve *bar) {
    if (bar->value <= bar->page) {
        bar->value = 0;
    } else {
        bar->value = bar->value - bar->page;
    }
}
