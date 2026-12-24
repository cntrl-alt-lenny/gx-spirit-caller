#include "../game/ov009_core.h"

/* While a card is shown, the Y button turns the page of its text. */
int Ov009_UpdateDisplay(Display *display) {
    if (display->cardShown != 0) {
        CardText_SetCard(display->card);
        if (CardText_HasMore() != 0) {
            if (gKeys.pressed & KEY_Y) {
                CardText_TurnPage();
            }
        }
        CardText_Update();
    }
    return 1;
}
