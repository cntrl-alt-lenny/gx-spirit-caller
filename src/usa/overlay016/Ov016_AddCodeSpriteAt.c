#include "../game/ov016_core.h"

void Ov016_AddCodeSpriteAt(CodeInput *input, int animation, int frame, int x, int y, int priority,
    int order) {
    Button place;

    place.x = x;
    place.y = y;
    place.priority = priority;
    place.order = order;
    Ov016_AddCodeSprite(input, animation, frame, &place);
}
