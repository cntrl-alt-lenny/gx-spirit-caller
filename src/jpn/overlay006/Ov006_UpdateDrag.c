#include "../game/ov006_core.h"

/* The card follows the pen. Returns 1 when the pen has let it go. */
int Ov006_UpdateDrag(Drag *drag) {
    int penX;
    int penY;

    if (drag->active == 0) {
        return 1;
    }
    if (Touch_IsReleased()) {
        PLAY_SOUND(SOUND_CARD_DIVIDE);
        drag->active = 0;
        return 1;
    }
    if (Touch_IsHeld()) {
        int x;
        int y;

        Touch_GetPoint(&penX, &penY);
        x = penX - drag->penX;
        y = penY - drag->penY;
        REG_DB_BG2OFS = SCROLL_X(-(drag->x + x)) | SCROLL_Y(-(drag->y + y));
        Script_SetSharedValue(6, x);        /* for the scripts */
        Script_SetSharedValue(7, y);
    }
    if (drag->redraw) {
        Ov006_DrawDraggedCard(drag);
        drag->redraw = 0;
    }
    return 0;
}
