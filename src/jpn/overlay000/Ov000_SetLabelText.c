#include "../game/ov000_story.h"

void Ov000_SetLabelText(Label *label, char *text, int size) {
    label->text = text;
    label->size = size;
    label->changed = 1;
}
