#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

void Ov002_SelectListCardByOrder(int order) {
    u32 i;

    for (i = 0; i < CARD_LIST.count; i++) {
        if (order == (CARD_LIST.areaAndOrder[i] >> 8)) {
            CARD_LIST.chosen = i;
            return;
        }
    }
    CARD_LIST.chosen = -1;
}
