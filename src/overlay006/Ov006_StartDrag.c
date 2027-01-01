#include "game/ov006_core.h"

/* x and y are where the card is on the page. */
int Ov006_StartDrag(Drag *drag, int x, int y, int column, int row, int card) {
    drag->x = x;
    drag->y = y;
    drag->column = column;
    drag->row = row;
    drag->card = card;
    drag->active = 1;
    drag->redraw = 1;
    Touch_GetPoint(&drag->penX, &drag->penY);
    Ov006_InitDragLayer(drag);
    Ov006_ShowDrag(drag, 1);
    Script_SetSharedValue(SHARED_DRAG_X, 0);
    Script_SetSharedValue(SHARED_DRAG_Y, 0);
    return 1;
}
