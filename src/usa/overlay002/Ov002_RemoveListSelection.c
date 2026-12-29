#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

void Ov002_RemoveListSelection(int removedOrder) {
    int i;

    for (i = 0; i < CARD_LIST.count; i++) {
        int order = Ov002_GetListSelectionOrder(i);
        if (order == removedOrder) {
            Ov002_SetListSelectionOrder(i, 0);
        } else if (order > removedOrder) {
            Ov002_SetListSelectionOrder(i, order - 1);
        }
    }
}
