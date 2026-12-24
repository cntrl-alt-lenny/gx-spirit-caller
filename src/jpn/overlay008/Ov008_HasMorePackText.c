#include "../game/ov008_core.h"

/* Does the text of the pack have another page? */
int Ov008_HasMorePackText(void) {
    return gOv008_InfoPointer->morePages;
}
