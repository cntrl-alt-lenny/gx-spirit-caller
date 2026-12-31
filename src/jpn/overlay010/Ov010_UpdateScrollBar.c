#include "../game/ov010_core.h"

#define THUMB_HEIGHT 21

/* Moves the thumb with the touch, unless the bar is disabled, and adds arrows and thumb. */
int Ov010_UpdateScrollBar(RangeScrollBar *bar, SpriteManager *manager, Sprite **out) {
    int room = NNS_G2dGetOamManagerOamCapacity(&manager->oam);
    int x, y;
    int count = 0;
    int i;
    ScrollBarArea *area;

    if (!bar->disabled) {
        Ov005_UpdateScrollBar(&bar->base);
    }
    if (bar->base.action != SCROLL_NONE) {
        bar->moved = 1;
    }
    if (Touch_IsHeld()) {
        area = bar->base.areas;
        Touch_GetPoint(&x, &y);
        for (i = 0; i < SCROLL_AREAS; i++, area++) {
            if (x >= area->left && x <= area->right && y >= area->top && y <= area->bottom) {
                bar->touched[i] = 1;
            } else {
                bar->touched[i] = 0;
            }
        }
        {
            int top = bar->base.track.top + bar->base.value;

            if (x >= bar->base.track.left && x <= bar->base.track.right && y >= top
                && y <= top + THUMB_HEIGHT) {
                bar->touched[SCROLL_AREAS] = 1;
            } else {
                bar->touched[SCROLL_AREAS] = 0;
            }
        }
    } else {
        for (i = 0; i < SCROLL_AREAS + 1; i++) {
            bar->touched[i] = 0;
        }
    }
    count += Ov010_AddScrollBarSprite(bar, SCROLL_AREA_BACK, BAR_CELL_BACK, out, &room);
    count += Ov010_AddScrollBarSprite(bar, SCROLL_AREA_ON, BAR_CELL_ON, out, &room);
    count += Ov010_AddScrollBarSprite(bar, SCROLL_AREAS, BAR_CELL_THUMB, out, &room);
    return count;
}
