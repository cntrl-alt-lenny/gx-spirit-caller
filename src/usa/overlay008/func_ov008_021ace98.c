/* The pack does not become the selected one (gOv008_PackList.selected), as it does in the European
 * version. */
#include "../game/ov008_core.h"

/* Forgets the order for the pack under the cursor. */
void Ov008_OrderNone(void) {
    int row;

    gOv008_CopiesPage.marks[0] = gOv008_CopiesPage.marks[1] = 0;
    row = gOv008_PackList.first + gOv008_PackList.column;
    gOv008_Shop.packs[row].ordered[0] = 0;
    gOv008_Shop.packs[row].ordered[1] = 0;
    Ov008_UpdateTotalPrice();
}
