#include "../game/ov016_core.h"

/* Adds a sprite at a button, moved by (dx, dy). */
void Ov016_AddButtonSprite(FriendMenu *menu, int animation, int frame, Button *button, int dx,
    int dy) {
    Button place;

    place.x = button->x + dx;
    place.y = button->y + dy;
    place.priority = button->priority;
    place.order = button->order;
    Ov016_AddSprite(menu, animation, frame, &place);
}
