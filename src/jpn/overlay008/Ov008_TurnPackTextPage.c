#include "../game/ov008_core.h"

/* Goes to the next page of the text, if there is one and this one is complete. */
void Ov008_TurnPackTextPage(void) {
    if (gOv008_InfoPointer->morePages == 0) {
        return;
    }
    if (gOv008_InfoPointer->drawing != 0) {
        return;
    }
    Ov008_StartPackText(1);
}
