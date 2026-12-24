#include "../game/ov008_core.h"

void Ov008_UpdateTotalPrice(void) {
    gOv008_CopiesPage.total = Ov008_GetTotalPrice();
}
