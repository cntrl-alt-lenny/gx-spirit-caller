#include "../game/ov000_story.h"

void Ov000_ScrollPageDown(Ov000Curve *bar) {
    bar->value = bar->value + bar->page;
    if ((u32)(bar->total - bar->page) < (u32)bar->value) {
        bar->value = bar->total - bar->page;
    }
}
