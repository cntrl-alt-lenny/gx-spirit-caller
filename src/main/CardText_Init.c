#include "game/card_text.h"
#include "game/link_kind.h"

/* Leave 16 pixels for the link indicator during a linked game. */
void CardText_Init(int background, int foreground) {
    gCardText.background = background;
    gCardText.foreground = foreground;
    CardText_SetView(CARD_SHOW_ALL);
    CardText_SetVisible(0);
    gCardText.id = -1;
    gCardText.hasMore = 0;
    gCardText.phase = PAGE_IDLE;
    gCardText.availableWidth = Link_GetKind() != LINK_NONE ? 240 : 256;
}
