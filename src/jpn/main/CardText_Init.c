#include "../game/card_text.h"

/* Select how much of the card to show. */
extern void func_0202cc38(int mode);
extern void CardText_SetVisible(int active);

/* Leave 16 pixels for the link indicator during a linked game. */
void CardText_Init(int background, int foreground) {
    gCardText.background = background;
    gCardText.foreground = foreground;
    func_0202cc38(CARD_SHOW_ALL);
    CardText_SetVisible(0);
    gCardText.id = -1;
    gCardText.hasMore = 0;
    gCardText.phase = PAGE_IDLE;
    gCardText.availableWidth = Link_GetKind() != 0 ? 240 : 256;
}
