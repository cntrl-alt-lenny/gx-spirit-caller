#include "../game/ov008_core.h"

void Ov008_DrawCardText(void) {
    if (gOv008_InfoPointer->shown) {
        CardText_Draw();
    }
}
