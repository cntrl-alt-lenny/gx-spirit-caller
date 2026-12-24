#include "../game/ov008_core.h"

void Ov008_FindPacksOnSale(void) {
    gOv008_Shop.packsOnSale = PackShop_GetPacksOnSale();
}
