#include "../game/ov019_core.h"

void Ov019_AddSpriteAt(DuelistList *list, int animation, int frame, u16 x, int y, int priority,
    int order) {
    Button place;

    place.x = x;
    place.y = y;
    place.priority = priority;
    place.order = order;
    Ov019_AddSprite(list, animation, frame, &place);
}
