#include "../game/ov008_core.h"

/* One frame of the upper screen while it shows a pack. */
void Ov008_UpdatePackInfo(int nextPage) {
    Ov008_SetInfoPack(gOv008_InfoPointer->pack, 0);
    if (Ov008_HasMorePackText() != 0 && nextPage != 0) {
        Ov008_TurnPackTextPage();
    }
    Ov008_DrawPackText();
}
