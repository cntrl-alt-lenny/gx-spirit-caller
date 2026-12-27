#include "../game/card_text.h"

void CardText_TurnPage(void) {
    if (gCardText.visible != 0 && gCardText.hasCard != 0 && gCardText.hasMore != 0) {
        if (gCardText.phase == PAGE_IDLE) {
            CardText_StartPage(1);
            PLAY_SOUND(0x35);
        }
    }
}
