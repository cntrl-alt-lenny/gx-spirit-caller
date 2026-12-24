#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_InitLabel(Label *label, int width, int height, int tiles, int engine, int unk1c_18,
    int order, int palette, int colour, int shadow) {
    Fill32(0, label, sizeof(Label));
    label->width = width;
    label->height = height;
    label->tiles = tiles;
    label->engine = engine;
    label->unk1c_18 = unk1c_18;
    label->order = order;
    label->palette = palette;
    label->colour = colour;
    label->shadow = shadow;
    label->draw = Text_DrawOwnWithOutline;
}
