#include "../game/card_text.h"
#include <nitro/mi.h>

extern void CardText_DrawName(void);
extern void CardText_DrawData(void);

/* ID 1 keeps the panel enabled but draws card zero. */
void CardText_SetCard(int id) {
    if (gCardText.visible == 0) {
        return;
    }
    gCardText.hasCard = id > 0 ? 1 : 0;
    if (id == 1) {
        id = 0;
    }
    if (gCardText.hasCard == 0) {
        if (gCardText.id != id) {
            MIi_CpuClearFast(0, Layer_GetMap(gCardText.background), 0xc0);
        }
        gCardText.id = id;
        CardText_DrawPageIndicator(0);
        return;
    }
    if (gCardText.id == id && gCardText.redraw == 0) {
        return;
    }
    Text_SetLanguage(gSave.language);
    switch (gCardText.mode) {
    case CARD_SHOW_ALL:
    default:
        gCardText.id = id;
        CardText_DrawName();
        CardText_DrawData();
        CardText_StartPage(0);
        break;
    case CARD_NAME_ONLY:
        gCardText.id = id;
        CardText_DrawName();
        gCardText.id = 0;
        CardText_DrawData();
        CardText_StartPage(0);
        gCardText.phase = PAGE_IDLE;
        gCardText.id = id;
        break;
    case CARD_HIDE_DESCRIPTION:
        gCardText.id = id;
        CardText_DrawName();
        CardText_DrawData();
        gCardText.id = 0;
        CardText_StartPage(0);
        gCardText.phase = PAGE_IDLE;
        gCardText.id = id;
        break;
    }
    gCardText.redraw = 0;
}
