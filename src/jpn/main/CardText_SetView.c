#include "../game/card_text.h"

/* Changing which parts are visible forces a redraw even for the same card. */
void CardText_SetView(int mode) {
    gCardText.mode = mode;
    gCardText.redraw = 1;
}
