#include "../game/card_text.h"

int CardText_HasMore(void) {
    return gCardText.visible != 0 && gCardText.hasCard != 0 && gCardText.hasMore != 0;
}
