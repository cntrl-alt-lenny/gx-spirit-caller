#include "ov004_wifi.h"

void Ov004_PlaceScrollThumb(int position) {
    Ov004_SetSpritePosition(gOv004_ScrollBar->thumb, UI_WHOLE_SPRITE, gOv004_ScrollBar->corner.x,
                            position + gOv004_ScrollBar->corner.y);
    gOv004_ScrollBar->position = position;
}
