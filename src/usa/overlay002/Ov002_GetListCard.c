#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

Ov002CardWord *Ov002_GetListCard(int index) {
    return &LIST_CARDS[index];
}
