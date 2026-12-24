#include "../game/ov008_core.h"

/* One frame of the upper screen while it shows a card. */
void Ov008_UpdateCardText(int nextPage) {
    if (gOv008_InfoPointer->shown == 0) {
        return;
    }
    CardText_SetCard(gOv008_InfoPointer->card);
    if (CardText_HasMore() != 0 && nextPage != 0) {
        CardText_TurnPage();
    }
    CardText_Update();
}
