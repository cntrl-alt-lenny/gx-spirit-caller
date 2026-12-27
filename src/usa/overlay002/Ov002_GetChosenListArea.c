#include "../game/ov002_list.h"

int Ov002_GetChosenListArea(void) {
    int i = CARD_LIST.chosen;

    return LIST_AREAS[i] & 0xff;
}
