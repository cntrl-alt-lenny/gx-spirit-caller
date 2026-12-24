/* Draws a portrait, unless it is beside the screen. Spirits float up and down. */
#include "../game/ov000_story.h"

void Ov000_DrawPortrait(Portrait *portrait) {
    Point position;
    int first, i;

    if (!portrait->shown) {
        return;
    }
    first = portrait->expression * PARTS;
    position.x = portrait->x + FX(128);
    position.y = portrait->y + FX(96);
    if (position.x >= FX(383)) {
        return;
    }
    if (position.x <= FX(-127)) {
        return;
    }
    if (Duelist_IsSpirit(portrait->person)) {
        position.y += SINE(gOv000_Story.floatTime * 65535 / 255) * 8;
        gOv000_Story.floatTime++;
    }
    for (i = first; i < first + PARTS; i++) {
        if (portrait->sprites[i] != 0) {
            SpriteList_AddCell(ENGINE_SUB, portrait->sprites[i]->cell, &position.x, (u16)i, 0, 0,
                portrait->order, portrait->priority, portrait->pictureOffset,
                portrait->paletteOffset, 0, 0);
        }
    }
}
