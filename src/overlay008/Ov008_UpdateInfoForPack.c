#include "game/ov008_core.h"

/* Shows the pack under the cursor on the upper screen; Y or the sign at the top right turns the
 * page of its text. */
void Ov008_UpdateInfoForPack(void) {
    int nextPage = 0;
    int row = gOv008_PackList.first + gOv008_PackList.column;
    Pack *pack = &gOv008_Shop.packs[row];

    Ov008_SetInfoPercent(pack->percent);
    Ov008_SetInfoPack(pack->id, 0);
    if (Ov008_HasMorePackText() != 0) {
        if (Ov008_IsTouched(TOUCH_NEXT_PAGE) != 0) {
            if (func_02006164() != 0) {
                nextPage = 1;
            }
        } else {
            if (data_02104bac.pressed & KEY_Y) {
                nextPage = 1;
            }
        }
    }
    Ov008_UpdatePackInfo(nextPage);
}
