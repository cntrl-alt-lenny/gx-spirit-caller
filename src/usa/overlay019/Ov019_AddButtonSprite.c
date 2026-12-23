#include "../game/ov019_core.h"

/* Adds a sprite at a button, moved by (dx, dy). */
void Ov019_AddButtonSprite(DuelistList *list, int animation, int frame, Button *button, int dx,
    int dy) {
    Button place;

    place.x = button->x + dx;
    place.y = button->y + dy;
    place.priority = button->priority;
    place.order = button->order;
    Ov019_AddSprite(list, animation, frame, &place);
}
