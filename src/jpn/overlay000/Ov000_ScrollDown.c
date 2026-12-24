#include "../game/ov000_story.h"

void Ov000_ScrollDown(Ov000Curve *bar) {
    if ((u32)(bar->total - bar->page) > (u32)bar->value) {
        bar->value++;
    }
}
