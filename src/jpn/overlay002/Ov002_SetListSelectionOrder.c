#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

void Ov002_SetListSelectionOrder(int index, int order) {
    if (index < LIST_CAPACITY) {
        u16 *entries = LIST_AREAS;
        entries[index] = (u8)entries[index] | ((u8)order << 8);
    }
}
