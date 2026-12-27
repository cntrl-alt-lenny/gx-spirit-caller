#include "../game/ov002_list.h"

Ov002CardWord *Ov002_GetChosenListCard(void) {
    return &LIST_CARDS[CARD_LIST.chosen];
}
