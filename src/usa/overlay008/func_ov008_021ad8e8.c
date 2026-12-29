#include "../game/ov008_core.h"

/* The price of all ordered copies. For the selected pack the marks of the copies page count. */
int Ov008_GetTotalPrice(void) {
    int i;
    int total = 0;
    int price;
    Pack *pack = gOv008_Shop.packs;
    int count, high;

    for (i = 0; i < PACKS; i++, pack++) {
        price = pack->price;
        if (i == gOv008_PackList.selected) {
            count = Ov008_CountBits(gOv008_CopiesPage.marks[0]);
            high = Ov008_CountBits(gOv008_CopiesPage.marks[1]);
        } else {
            count = Ov008_CountBits(pack->ordered[0]);
            high = Ov008_CountBits(pack->ordered[1]);
        }
        count += high;
        total += count * price;
    }
    return total;
}
