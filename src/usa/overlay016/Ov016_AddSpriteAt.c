#include "../game/ov016_core.h"

void Ov016_AddSpriteAt(FriendMenu *menu, int animation, int frame, u16 x, int y, int priority,
    int order) {
    Button place;

    place.x = x;
    place.y = y;
    place.priority = priority;
    place.order = order;
    Ov016_AddSprite(menu, animation, frame, &place);
}
