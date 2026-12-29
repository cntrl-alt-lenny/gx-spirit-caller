#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

int Ov002_GetListSelectionOrder(int index) {
    return (int)LIST_AREAS[index] >> 8;
}
