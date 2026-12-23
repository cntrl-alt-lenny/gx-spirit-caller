#include "../game/ov017_core.h"

void Ov017_AddSpriteAt(ClosetMenu *menu, int animation, int frame, u16 x, int y, int priority,
    int order) {
    Button place;

    place.x = x;
    place.y = y;
    place.priority = priority;
    place.order = order;
    Ov017_AddSprite(menu, animation, frame, &place);
}
