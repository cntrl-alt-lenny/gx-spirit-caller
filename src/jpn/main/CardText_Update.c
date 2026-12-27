#include "../game/card_text.h"

int CardText_Update(void) {
    if (gCardText.visible == 0) {
        return 0;
    }
    gCardText.frame++;
    if (gCardText.hasCard != 0) {
        gCardText.scroll++;
        if (gCardText.scroll >= gCardText.nameWidth + 96) {
            gCardText.scroll = 0;
        }
    }
    return 1;
}
